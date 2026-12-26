// Live native check: see recomp_verify.hpp.
#include "recomp_verify.hpp"

#include "core/core.hpp"
#include "gt_arena.h"
#include "gt_native_fn.h"
#include "native_host.hpp"
#include "recomp_bridge.hpp"

#include <algorithm>
#include <bit>
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <filesystem>
#include <fstream>
#include <functional>
#include <sys/mman.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
#include <unordered_map>
#include <unordered_set>

namespace psprecomp {
extern std::uint32_t g_host_image_begin, g_host_image_end; // tools/recomp/patches/0320
}

namespace gt::native {
using gt::core::hex32;
using gt::core::log_line;
namespace {

constexpr long kChildSeconds = 5; // of processor time, so a loaded machine does not matter
constexpr std::size_t kMaxDiffs = 6u;

enum class Status : std::uint32_t { None, Done, Differs, Stopped };

// How a child runs the function. Garbage: recompiled, with everything a function may not read (dead stack,
// scratch and saved registers) inverted at entry, or zero where the original uses an inverted word as a pointer.
enum class Version : std::uint8_t { Native, Garbage, NativeGarbage, Recompiled };

bool runs_native(Version v) { return v == Version::Native || v == Version::NativeGarbage; }

struct Result {
    std::uint32_t v0, v1, f0;
    std::uint64_t imports;
};

// The calls the checked function made itself.
constexpr std::size_t kMaxCalls = 4096u;
struct Calls {
    std::uint32_t count;
    struct Call {
        std::uint32_t guest, arg[8], farg[8], stack[4];
        std::uint32_t bad_pointers; // arguments native code passed as pointers above 4 GiB
        bool tail;                  // the function's last act: the result is the callee's
    } call[kMaxCalls];
};

// Shared with the children: the other versions' results, then the comparison's verdict.
struct Shared {
    Status status;
    Result native, garbage;
    Calls calls[4];
    char text[1024];
    Calls &made_by(Version v) { return calls[static_cast<std::size_t>(v)]; }
};

struct State {
    psprecomp::Runtime *host{};
    std::function<void()> after_fork;
    std::string report_dir;
    std::ofstream report;
    std::unordered_set<std::uint32_t> only;    // guest addresses
    std::unordered_map<std::uint32_t, std::uint32_t> calls;
    std::unordered_set<std::uint32_t> failed;
    Shared *shared{};
    std::uint8_t *ram{}, *vram{};                 // shared copies of the native body's memory
    std::uint8_t *garbage_ram{}, *garbage_vram{}; // and of the garbage run's
    std::vector<std::uint32_t> starts;            // guest addresses of all functions, ascending
    Version version{};                            // of this child
    std::uint32_t checked{}, checked_end{};       // its function
    std::uint32_t last_ra{};                      // of the last call logged
    std::uint64_t checks{};
    bool zero_garbage{};
    bool every_call{};
    bool child{};
};
State s;

bool due(std::uint32_t guest)
{
    if (s.child || (!s.only.empty() && !s.only.contains(guest)) || s.failed.contains(guest)) return false;
    const std::uint32_t n = ++s.calls[guest];
    if (!s.every_call && (n > 1024u || !std::has_single_bit(n))) return false; // 1, 2, 4, ..., 1024
    return *native_signature(guest) != '\0';
}

void say(const std::string &text)
{
    std::snprintf(s.shared->text, sizeof s.shared->text, "%s", text.c_str());
}

struct GuestStack {
    std::uint32_t lo, entry_sp, hi; // of the current guest thread
};

// A native string literal and the EBOOT's copy of it.
bool same_text(std::uint32_t native, std::uint32_t recomp)
{
    if (native < psprecomp::g_host_image_begin || native >= psprecomp::g_host_image_end) return false;
    const auto &ram = s.host->memory();
    if (!ram.contains(recomp, 1u)) return false;
    for (std::uint32_t i = 0; i < 4096u && ram.contains(recomp + i, 1u); ++i) {
        const std::uint8_t c = ram.load8(recomp + i);
        if (ram.load8(native + i) != c) return false;
        if (c == 0u) return i != 0u;
    }
    return false;
}

// A word the native body stored that stands for the recompiled one: a native function address for its
// guest address, or the address of a native local (fiber stack) for one of a guest local.
// Recompiled callees of the native body push below its caller's frame, not below a frame of its own, so
// addresses of their (dead) locals differ too.
bool same_word(std::uint32_t native, std::uint32_t recomp, const GuestStack &stack)
{
    if (native == recomp || same_text(native, recomp)) return true;
    if (native >= stack.lo && native < stack.entry_sp && recomp >= stack.lo && recomp < stack.entry_sp) return true;
    if (native >= kFiberStackBase && native < kFiberStackEnd && recomp >= stack.lo && recomp < stack.hi) return true;
    return recomp != 0u &&
           gt_guest_for_native_fn(reinterpret_cast<const void *>(static_cast<std::uintptr_t>(native))) == recomp;
}

GuestStack guest_stack(std::uint32_t entry_sp)
{
    const auto t = gt::core::g_threads.threads.find(gt::core::g_threads.current_uid);
    if (t != gt::core::g_threads.threads.end() && entry_sp >= t->second.stack_bottom && entry_sp < t->second.stack_top)
        return {t->second.stack_bottom, entry_sp, t->second.stack_top};
    return {entry_sp, entry_sp, entry_sp};
}

void log_call(const psprecomp::AllegrexContext &ctx, std::uint32_t guest, bool from_native, std::uint32_t bad_pointers)
{
    if (!s.child || guest == s.checked || from_native != runs_native(s.version)) return;
    Calls &log = s.shared->made_by(s.version);
    if (log.count == kMaxCalls) return;
    if (!from_native) {
        // A call returns into its caller, a tail call where the function itself returns. A callee's own tail
        // call returns there too: the jal says where its caller went, a jalr's first target is its own.
        const std::uint32_t ra = ctx.gpr[31];
        const bool same_site = ra == s.last_ra;
        if (ra >= s.checked + 8u && ra < s.checked_end) {
            const std::uint32_t jump = s.host->memory().load32(ra - 8u);
            if (jump >> 26u == 3u ? (ra & 0xF0000000u) + ((jump & 0x03FFFFFFu) << 2u) != guest
                                  : same_site && log.call[log.count - 1u].guest != guest)
                return;
        } else if (ra != kReturnPc || same_site) {
            return;
        }
        s.last_ra = ra;
    }
    Calls::Call &c = log.call[log.count++];
    c.guest = guest;
    c.bad_pointers = bad_pointers;
    c.tail = !from_native && ctx.gpr[31] == kReturnPc;
    for (std::size_t i = 0; i < 8u; ++i) {
        c.arg[i] = ctx.gpr[4u + i];
        c.farg[i] = ctx.fpr_bits(12u + i);
    }
    for (std::uint32_t i = 0; i < 4u; ++i) c.stack[i] = s.host->memory().load32(ctx.gpr[29] + 4u * i);
}

// "call N FUNCTION argument K native=.. recomp=.." for the first call that differs, "" when none does. Only
// arguments in the callee's signature count: the rest is what happened to be in the registers.
std::string first_call_difference(const GuestStack &stack)
{
    const Calls &n = s.shared->made_by(Version::Native), &r = s.shared->made_by(Version::Recompiled);
    const auto elf = [](std::uint32_t guest) { return hex32(guest - GT_GUEST_LOAD_BASE); };
    for (std::uint32_t i = 0; i < std::max(n.count, r.count); ++i) {
        const std::string at = "call " + std::to_string(i + 1u) + " ";
        if (i >= n.count) return at + "native=none recomp=" + elf(r.call[i].guest) + "; ";
        if (i >= r.count) return at + "native=" + elf(n.call[i].guest) + " recomp=none; ";
        const Calls::Call &x = n.call[i], &y = r.call[i];
        if (x.guest != y.guest) return at + "native=" + elf(x.guest) + " recomp=" + elf(y.guest) + "; ";
        const auto differ = [&](const std::string &what, std::uint32_t p, std::uint32_t q) {
            return at + elf(x.guest) + " " + what + " native=" + hex32(p) + " recomp=" + hex32(q) + "; ";
        };
        const char *sig = native_signature(x.guest);
        std::uint32_t gpr = 0, fpr = 0; // PSP argument slots, as PspArgs in recomp_bridge.cpp
        for (const char *t = *sig != '\0' ? sig + 1 : sig; *t != '\0'; ++t) {
            if (*t == 'f' && fpr < 8u) {
                if (x.farg[fpr] != y.farg[fpr]) return differ("f" + std::to_string(12u + fpr), x.farg[fpr], y.farg[fpr]);
                ++fpr;
                continue;
            }
            const std::uint32_t words = *t == 'l' || *t == 'd' ? 2u : 1u;
            if (words == 2u) gpr += gpr & 1u;
            for (std::uint32_t w = 0; w < words && gpr < 12u; ++w, ++gpr) {
                const std::uint32_t p = gpr < 8u ? x.arg[gpr] : x.stack[gpr - 8u];
                const std::uint32_t q = gpr < 8u ? y.arg[gpr] : y.stack[gpr - 8u];
                if (!same_word(p, q, stack)) return differ("argument " + std::to_string(gpr + 1u), p, q);
            }
        }
    }
    return {};
}

// A failed check's calls, native then recompiled, in `report`.d/ADDR.calls.txt: number, function, a0-a3, f12, f13.
void write_calls(std::uint32_t guest)
{
    std::ofstream out(s.report_dir + "/" + hex32(guest - GT_GUEST_LOAD_BASE) + ".calls.txt");
    for (const Version v : {Version::Native, Version::Recompiled}) {
        const Calls &made = s.shared->made_by(v);
        for (std::uint32_t i = 0; i < made.count; ++i) {
            const Calls::Call &c = made.call[i];
            out << (v == Version::Native ? "native " : "recomp ") << i + 1u << ' ' << hex32(c.guest - GT_GUEST_LOAD_BASE);
            for (std::size_t k = 0; k < 4u; ++k) out << ' ' << hex32(c.arg[k]);
            out << ' ' << hex32(c.farg[0]) << ' ' << hex32(c.farg[1]) << '\n';
        }
    }
}

// A pointer with the right lower half and a wrong upper one: the callee did not notice, a native one would.
// Where the lower half differs too, the register was left over from something else and nobody reads it.
std::string bad_pointer(const Calls &n, const Calls &r)
{
    for (std::uint32_t i = 0; i < std::min(n.count, r.count) && n.call[i].guest == r.call[i].guest; ++i)
        for (std::uint32_t k = 0; k < 8u; ++k)
            if ((n.call[i].bad_pointers >> k & 1u) != 0u && n.call[i].arg[k] != 0u && n.call[i].arg[k] == r.call[i].arg[k])
                return "native code produced a pointer above 4 GiB: argument " + std::to_string(k + 1u) + " of " +
                       hex32(n.call[i].guest - GT_GUEST_LOAD_BASE);
    return {};
}

bool same_path(const Calls &a, const Calls &b)
{
    if (a.count != b.count || a.count == kMaxCalls) return false;
    return std::equal(a.call, a.call + a.count, b.call, [](const auto &x, const auto &y) { return x.guest == y.guest; });
}

// Last child, after the recompiled version returned: its state against the native body's. With
// `use_garbage`, bytes that the garbage run left different do not count, if it ran the same way: the
// original leaves them undefined.
void compare(const psprecomp::AllegrexContext &ctx, std::uint32_t guest, const GuestStack &stack, bool use_garbage)
{
    std::string text;
    std::size_t diffs = 0, undefined = 0;
    const Result &n = s.shared->native, &g = s.shared->garbage;
    const bool ran_garbage = use_garbage;
    use_garbage = use_garbage && g.imports == gt::core::g_dispatch_count &&
                  same_path(s.shared->made_by(Version::Garbage), s.shared->made_by(Version::Recompiled));
    const auto word = [&](const auto &where, std::uint32_t native, std::uint32_t recomp, std::uint32_t garbage) {
        if (same_word(native, recomp, stack)) return;
        if (use_garbage) {
            std::uint32_t undefined_bytes = 0;
            for (std::uint32_t byte = 0xFFu; byte != 0u; byte <<= 8u)
                if (((recomp ^ garbage) & byte) != 0u) undefined_bytes |= byte;
            if (((native ^ recomp) & ~undefined_bytes) == 0u) {
                ++undefined;
                return;
            }
        }
        if (++diffs <= kMaxDiffs)
            text += (text.empty() ? "" : "; ") + where() + " native=" + hex32(native) + " recomp=" + hex32(recomp);
    };
    // A tail call to a function without a result leaves whatever that one did in v0.
    const Calls &calls = s.shared->made_by(Version::Recompiled);
    const bool no_result = calls.count != 0u && calls.call[calls.count - 1u].tail &&
                           *native_signature(calls.call[calls.count - 1u].guest) == 'v';
    const char ret = no_result ? 'v' : *native_signature(guest);
    if (ret == 'f') {
        word([] { return std::string("f0"); }, n.f0, ctx.fpr_bits(0), g.f0);
    } else if (ret != 'v') {
        word([] { return std::string("v0"); }, n.v0, ctx.gpr[2], g.v0);
        if (ret == 'l' || ret == 'd') word([] { return std::string("v1"); }, n.v1, ctx.gpr[3], g.v1);
    }
    const auto region = [&](std::uint32_t base, const std::uint8_t *live, const std::uint8_t *native,
                            const std::uint8_t *garbage, std::size_t size) {
        for (std::size_t block = 0; block < size; block += 4096u) {
            if (std::memcmp(live + block, native + block, 4096u) == 0) continue;
            for (std::size_t o = block; o < block + 4096u; o += 4u) {
                std::uint32_t x, r, z;
                std::memcpy(&x, native + o, 4);
                std::memcpy(&r, live + o, 4);
                std::memcpy(&z, garbage + o, 4);
                const std::uint32_t a = base + static_cast<std::uint32_t>(o);
                if (a < 0x08800000u && a >= GT_ARENA_BASE) continue; // native frames, HLE scratch (kernel RAM)
                if (a >= stack.lo && a < stack.entry_sp) continue;   // dead guest frames
                word([a] { return hex32(a); }, x, r, z);
            }
        }
    };
    const auto ram = s.host->memory().ram_view();
    const auto vram = s.host->memory().vram_view();
    region(GT_ARENA_BASE, ram.data(), s.ram, s.garbage_ram, ram.size());
    region(0x04000000u, vram.data(), s.vram, s.garbage_vram, vram.size());
    if (!text.empty() && ran_garbage && !use_garbage) text += "; garbage run took another path";
    if (diffs > kMaxDiffs) text += "; " + std::to_string(diffs) + " in all";
    if (n.imports != gt::core::g_dispatch_count)
        text += (text.empty() ? "" : "; ") + std::string("imports native-recomp=") +
                std::to_string(static_cast<std::int64_t>(n.imports - gt::core::g_dispatch_count));
    if (text.empty()) {
        text = bad_pointer(s.shared->made_by(Version::Native), calls);
        if (!text.empty()) undefined = 0;
    }
    s.shared->status = text.empty() ? Status::Done : Status::Differs;
    if (text.empty() && undefined != 0u) text = std::to_string(undefined) + " words undefined in the original";
    say(text);
}

// End of a NativeGarbage child: bytes the native body left different this time are undefined too. Its value
// in the garbage run's copy excuses exactly those where the recompiled version has another one.
void merge_native_garbage(const psprecomp::AllegrexContext &ctx)
{
    const Result &n = s.shared->native;
    Result &g = s.shared->garbage;
    if (n.imports != gt::core::g_dispatch_count ||
        !same_path(s.shared->made_by(Version::Native), s.shared->made_by(Version::NativeGarbage)))
        return;
    const auto merge = [](const std::uint8_t *now, const std::uint8_t *native, std::uint8_t *garbage, std::size_t size) {
        for (std::size_t block = 0; block < size; block += 4096u) {
            if (std::memcmp(now + block, native + block, 4096u) == 0) continue;
            for (std::size_t o = block; o < block + 4096u; ++o)
                if (now[o] != native[o]) garbage[o] = native[o];
        }
    };
    const auto ram = s.host->memory().ram_view();
    const auto vram = s.host->memory().vram_view();
    merge(ram.data(), s.ram, s.garbage_ram, ram.size());
    merge(vram.data(), s.vram, s.garbage_vram, vram.size());
    if (ctx.gpr[2] != n.v0) g.v0 = n.v0;
    if (ctx.gpr[3] != n.v1) g.v1 = n.v1;
    if (ctx.fpr_bits(0) != n.f0) g.f0 = n.f0;
}

void fill_garbage(psprecomp::AllegrexContext &ctx, const GuestStack &stack)
{
    const auto fill = [](std::uint32_t old) { return s.zero_garbage ? 0u : ~old; };
    for (std::uint32_t a = stack.lo; a < stack.entry_sp; a += 4u)
        s.host->memory().store32(a, fill(s.host->memory().load32(a)));
    // at v0 v1 t4-t9, and s0-s7 fp: a callee saves those on the stack, where another reads them as its local.
    for (const std::size_t r : {1u, 2u, 3u, 12u, 13u, 14u, 15u, 16u, 17u, 18u, 19u, 20u, 21u, 22u, 23u, 24u, 25u, 30u})
        ctx.gpr[r] = fill(ctx.gpr[r]);
    for (std::uint32_t r = 0; r < 32u; ++r)
        if (r < 12u || r >= 20u) ctx.set_fpr_bits(r, ctx.fpr_bits(r) ^ 0x007FFFFFu); // stays finite
}

// Forks one child that runs `guest` to its return and reports; true when it returned.
bool run_child(HostCall &host, const psprecomp::AllegrexContext &entry, std::uint32_t guest, Version version,
               std::string *why, bool use_garbage = false)
{
    const bool native = runs_native(version);
    const std::string out = s.report_dir + "/" + hex32(guest - GT_GUEST_LOAD_BASE) + (native ? ".txt" : ".recomp.txt");
    s.shared->status = Status::None;
    s.shared->made_by(version).count = 0;
    pid_t pid = -1; // on a fiber stack, in shared memory: written only once the two processes are apart
    gt::core::g_log.flush();
    if (gt::core::g_trace) gt::core::g_trace->flush();
    host.on_host([&] {
        int copied[2];
        if (::pipe2(copied, O_CLOEXEC) != 0) return;
        const pid_t forked = ::fork();
        if (forked != 0) {
            // Fibers live in shared guest memory: this one must not run on before the child has its copy.
            char c;
            ::close(copied[1]);
            while (::read(copied[0], &c, 1) < 0 && errno == EINTR) {}
            ::close(copied[0]);
            pid = forked;
            return;
        }
        s.child = true;
        s.version = version;
        s.checked = guest;
        const auto next = std::upper_bound(s.starts.begin(), s.starts.end(), guest);
        s.checked_end = next == s.starts.end() ? guest : *next;
        const itimerval limit{{}, {kChildSeconds, 0}};
        ::setitimer(ITIMER_PROF, &limit, nullptr);
        ::alarm(12u * kChildSeconds); // a wait uses no processor time
        (void)gt::core::g_trace.release(); // its file belongs to the parent
        gt::core::g_log.setstate(std::ios::badbit);
        const int fd = ::open(out.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
        ::dup2(fd, STDERR_FILENO);
        ::dup2(fd, STDOUT_FILENO);
        if (gt_arena_privatize() != GT_ARENA_OK) {
            std::fprintf(stderr, "cannot copy guest memory: os error %d\n", gt_arena_last_os_error());
            ::_exit(4);
        }
        s.after_fork();
        pid = 0;
        ::close(copied[0]);
        ::close(copied[1]);
    });
    if (pid == 0) {
        psprecomp::AllegrexContext ctx = entry;
        const GuestStack stack = guest_stack(entry.gpr[29]);
        if (version == Version::Garbage) fill_garbage(ctx, stack);
        if (version == Version::NativeGarbage) fill_garbage(host.cpu(), stack); // what its callees get to see
        run_to_return(host, ctx, guest, native);
        host.on_host([&] {
            if (version == Version::Recompiled) {
                compare(ctx, guest, stack, use_garbage);
            } else if (version == Version::NativeGarbage) {
                merge_native_garbage(ctx);
                s.shared->status = Status::Done;
            } else {
                const auto ram = s.host->memory().ram_view();
                const auto vram = s.host->memory().vram_view();
                std::memcpy(native ? s.ram : s.garbage_ram, ram.data(), ram.size());
                std::memcpy(native ? s.vram : s.garbage_vram, vram.data(), vram.size());
                (native ? s.shared->native : s.shared->garbage) =
                    Result{ctx.gpr[2], ctx.gpr[3], ctx.fpr_bits(0), gt::core::g_dispatch_count};
                s.shared->status = Status::Done;
            }
            ::_exit(0);
        });
    }
    int status = 0;
    if (pid < 0) {
        *why = std::string("fork: ") + std::strerror(errno);
        return false;
    }
    while (::waitpid(pid, &status, 0) < 0 && errno == EINTR) {}
    if (s.shared->status == Status::Done || s.shared->status == Status::Differs) {
        std::error_code ec;
        std::filesystem::remove(out, ec);
        return true;
    }
    if (s.shared->status == Status::Stopped) {
        *why = "STOP\t" + std::string(s.shared->text);
    } else if (WIFSIGNALED(status) && (WTERMSIG(status) == SIGPROF || WTERMSIG(status) == SIGALRM)) {
        *why = "TIMEOUT\t" + std::to_string(kChildSeconds) + " s";
    } else {
        // The crash report's first lines: signal and fault address, then where.
        std::ifstream in(out);
        std::string line, text;
        while (std::getline(in, line))
            if (line.starts_with("[crash] SIG") || line.starts_with("[crash] rip=")) text += line.substr(8) + " ";
        *why = "CRASH\t" + (text.empty() ? "exit " + std::to_string(status) : text);
    }
    return false;
}

void check(HostCall &host, const psprecomp::AllegrexContext &ctx, std::uint32_t guest)
{
    ++s.checks;
    std::string row, why, recomp;
    if (!run_child(host, ctx, guest, Version::Native, &why)) {
        const bool returned = run_child(host, ctx, guest, Version::Recompiled, &recomp);
        if (why.starts_with("TIMEOUT") && !returned) {
            row = "LONG\tnative " + why.substr(8) + ", recompiled " + recomp; // says nothing about the native body
        } else {
            row = why;
            row.insert(row.find('\t') + 1u, first_call_difference(guest_stack(ctx.gpr[29])));
        }
    } else if (!run_child(host, ctx, guest, Version::Recompiled, &why)) {
        row = "LONG\tnative returned, recompiled " + why;
    } else {
        // The difference may be garbage the original computes with: see which bytes depend on it.
        std::string garbage_stopped;
        for (const bool zero : {false, true}) {
            if (s.shared->status != Status::Differs) break;
            s.zero_garbage = zero;
            const bool returned = run_child(host, ctx, guest, Version::Garbage, &why);
            if (!returned) garbage_stopped = "; garbage run: " + why;
            if (returned) (void)run_child(host, ctx, guest, Version::NativeGarbage, &why);
            (void)run_child(host, ctx, guest, Version::Recompiled, &why, returned);
            if (returned) garbage_stopped.clear();
            if (returned) break;
        }
        row = s.shared->status == Status::Done ? "PASS\t"
                                               : "DIFF\t" + first_call_difference(guest_stack(ctx.gpr[29]));
        row += s.shared->text;
        if (s.shared->status == Status::Differs) row += garbage_stopped;
    }
    if (!row.starts_with("PASS")) {
        s.failed.insert(guest);
        write_calls(guest);
    }
    s.report << hex32(guest - GT_GUEST_LOAD_BASE) << '\t' << s.calls[guest] << '\t' << row << std::endl;
}

constexpr EntryCheck kCheck{&due, &check, &log_call};

std::uint8_t *shared_map(std::size_t size)
{
    void *p = ::mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (p == MAP_FAILED) throw psprecomp::Error("native verify: cannot map the shared results");
    return static_cast<std::uint8_t *>(p);
}

} // namespace

void start_native_verify(psprecomp::Runtime &host, const std::string &report, const std::vector<std::uint32_t> &only,
                         bool every_call, std::function<void()> after_fork)
{
    s.host = &host;
    s.after_fork = std::move(after_fork);
    s.every_call = every_call;
    s.report_dir = report + ".d";
    std::filesystem::create_directories(s.report_dir);
    s.report.open(report, std::ios::out | std::ios::trunc);
    if (!s.report) throw psprecomp::Error("cannot write " + report);
    for (const std::uint32_t va : only) s.only.insert(GT_GUEST_VA(va));
    s.shared = reinterpret_cast<Shared *>(shared_map(sizeof(Shared)));
    s.ram = shared_map(host.memory().ram_view().size());
    s.vram = shared_map(host.memory().vram_view().size());
    s.garbage_ram = shared_map(host.memory().ram_view().size());
    s.garbage_vram = shared_map(host.memory().vram_view().size());
    gt_native_fn_for_each([](const GtNativeFnEntry *e, void *) { s.starts.push_back(e->guest_va); }, nullptr);
    std::sort(s.starts.begin(), s.starts.end());
    set_entry_check(&kCheck);
}

void finish_native_verify(const std::string &stop_reason)
{
    if (s.child) {
        say(stop_reason);
        s.shared->status = Status::Stopped;
        ::_exit(3);
    }
    if (s.host != nullptr)
        log_line("[verify] checks=" + std::to_string(s.checks) + " functions=" + std::to_string(s.calls.size()) +
                 " failed=" + std::to_string(s.failed.size()));
}

} // namespace gt::native
