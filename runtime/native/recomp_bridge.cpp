// Native <-> recompiled bridge: see recomp_bridge.hpp.
#include "recomp_bridge.hpp"

#include "gt_arena.h"
#include "gt_native_fn.h"
#include "gt_native_hle.h"
#include "native_host.hpp"
#include "psprecomp/common.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cstring>
#include <sstream>

using psprecomp::AllegrexContext;

extern "C" {
// Layouts shared with recomp_bridge_x64.S.
struct GtRecompCall {
    std::uint64_t gpr[6];
    std::uint64_t xmm[8];
    std::uint64_t rax;
    std::uint64_t xmm0;
    const std::uint64_t *stack; // the native caller's stack arguments
};
struct GtNativeInvoke {
    std::uint64_t gpr[6];
    std::uint64_t xmm[8];
    std::uint64_t rax;
    std::uint64_t xmm0;
    const std::uint64_t *stack;
    std::uint64_t nstack;
};
void gt_recomp_entry();
GT_GUEST_ABI void gt_native_invoke(const void *fn, GtNativeInvoke *call);
}
static_assert(offsetof(GtRecompCall, stack) == 128 && offsetof(GtNativeInvoke, nstack) == 136);

#ifndef _WIN32
extern "C" char __executable_start[], end[]; // linker-defined bounds of the (non-PIE) image
#endif

namespace psprecomp {
extern std::uint32_t g_host_image_begin, g_host_image_end; // tools/recomp/patches/0320
}

namespace gt::native {
namespace {

constexpr std::size_t kPatchSize = 11u;          // mov r11d, imm32; jmp rel32

enum class Mode : std::uint8_t { None, Native, Import, Recomp, RecompReached };

struct Fn {
    const void *native{};
    const char *sig{};
    std::uint32_t slot{}; // imports
    std::array<std::uint8_t, kPatchSize> body{}; // the bytes install() replaced
};

struct State {
    psprecomp::Runtime *code{};
    std::uint32_t lo{};                // guest address of mode[0]
    std::vector<Mode> mode;            // per guest code word
    std::vector<std::uint32_t> fn_at;  // per guest code word: index into fns
    std::vector<Fn> fns;
    std::uint64_t to_recomp{}, to_native{};
    const EntryCheck *check{};
    std::vector<void (*)(std::uint32_t, std::uint32_t, std::uint32_t)> host_natives;
    void (*listener)(psprecomp::Runtime &, AllegrexContext &, std::uint32_t){};
    std::uint32_t check_pc{}; // entry whose check is due: the hook left the generated code for run()
    std::uint32_t checked_pc{}; // entry just checked: the hook lets it through

    [[nodiscard]] std::uint32_t index(std::uint32_t pc) const noexcept { return (pc - lo) >> 2u; }
    [[nodiscard]] Mode at(std::uint32_t pc) const noexcept
    {
        const std::uint32_t i = index(pc);
        return pc >= lo && i < mode.size() && (pc & 3u) == 0u ? mode[i] : Mode::None;
    }
};
State g;

// Unknown signature: all eight integer argument registers, one 32-bit result.
const char *signature(const Fn &fn)
{
    return fn.sig != nullptr && *fn.sig != '\0' ? fn.sig : "piiiiiiii";
}

// PSP EABI argument slots: integers and pointers in a0..t3, single floats in f12..f19, 64-bit values in
// an even/odd register pair, everything after that on the stack in argument order.
class PspArgs {
public:
    // Register or stack word of the next argument of `words` 32-bit words (integer class).
    std::uint32_t *word(AllegrexContext &ctx, std::uint32_t *stack, std::uint32_t words)
    {
        if (words == 2u) gpr_ += gpr_ & 1u;
        if (gpr_ + words <= 8u) {
            std::uint32_t *r = &ctx.gpr[4u + gpr_];
            gpr_ += words;
            return r;
        }
        gpr_ = 8u;
        return stack_word(stack, words);
    }
    std::uint32_t *single(AllegrexContext &ctx, std::uint32_t *stack)
    {
        if (fpr_ < 8u) return reinterpret_cast<std::uint32_t *>(&ctx.fpr[12u + fpr_++]);
        return stack_word(stack, 1u);
    }
    [[nodiscard]] std::uint32_t stack_words() const noexcept { return stack_; }

private:
    std::uint32_t *stack_word(std::uint32_t *stack, std::uint32_t words)
    {
        if (words == 2u) stack_ += stack_ & 1u;
        std::uint32_t *w = stack + stack_;
        stack_ += words;
        return w;
    }
    std::uint32_t gpr_{}, fpr_{}, stack_{};
};

std::uint32_t *guest_words(std::uint32_t a)
{
    return reinterpret_cast<std::uint32_t *>(static_cast<std::uintptr_t>(a));
}

std::uint64_t narrow(char type, std::uint64_t v)
{
    switch (type) {
    case 'b': return static_cast<std::uint32_t>(static_cast<std::int8_t>(v));
    case 'B': return static_cast<std::uint8_t>(v);
    case 'h': return static_cast<std::uint32_t>(static_cast<std::int16_t>(v));
    case 'H': return static_cast<std::uint16_t>(v);
    case 'l': case 'd': return v;
    default: return static_cast<std::uint32_t>(v);
    }
}

constexpr std::uint32_t kMaxStackArgs = 32u;

// Native check only (a child process ends here): a pointer whose upper half is not zero comes from 32-bit
// arithmetic done in 64 bits or from an 8-byte read of a guest slot. The bridge would hide it.
bool bad_pointer(char type, std::uint64_t v) { return type == 'p' && (v >> 32u) != 0u && g.check != nullptr; }

void check_result(HostCall &host, char type, std::uint64_t v, const Fn &fn)
{
    if (!bad_pointer(type, v)) return;
    host.stop("native code produced a pointer above 4 GiB: result of " +
              psprecomp::hex32(gt_guest_for_native_fn(fn.native) - GT_GUEST_LOAD_BASE));
}

// Recompiled code reached native function `fn` with a call or tail call: runs it, returns to ra.
void call_native(HostCall &host, const Fn &fn, AllegrexContext &ctx)
{
    ++g.to_native;
    GtNativeInvoke call{};
    std::uint64_t stack[kMaxStackArgs];
    std::uint32_t ngpr = 0, nxmm = 0, nstack = 0;
    PspArgs args;
    std::uint32_t *const guest_stack = guest_words(ctx.gpr[29]);
    const char *sig = signature(fn);
    const char ret = *sig == '!' ? *++sig : *sig;
    for (const char *t = sig + 1; *t != '\0'; ++t) {
        const bool fp = *t == 'f' || *t == 'd';
        const std::uint32_t *w = *t == 'f' ? args.single(ctx, guest_stack)
                                           : args.word(ctx, guest_stack, *t == 'l' || *t == 'd' ? 2u : 1u);
        const std::uint64_t v = *t == 'l' || *t == 'd' ? w[0] | static_cast<std::uint64_t>(w[1]) << 32u
                                                       : narrow(*t, w[0]);
        if (fp && nxmm < 8u) call.xmm[nxmm++] = v;
        else if (!fp && ngpr < 6u) call.gpr[ngpr++] = v;
        else stack[nstack++] = v;
    }
    call.stack = stack;
    call.nstack = nstack;
    const std::uint32_t saved_sp = host.guest_sp;
    host.guest_sp = ctx.gpr[29];
    gt_native_invoke(fn.native, &call);
    host.guest_sp = saved_sp;
    check_result(host, ret, call.rax, fn);
    if (ret == 'f') {
        ctx.set_fpr_bits(0, static_cast<std::uint32_t>(call.xmm0));
    } else {
        const std::uint64_t v = ret == 'd' ? call.xmm0 : narrow(ret, call.rax);
        ctx.gpr[2] = static_cast<std::uint32_t>(v);
        if (ret == 'l' || ret == 'd') ctx.gpr[3] = static_cast<std::uint32_t>(v >> 32u);
    }
    ctx.pc = ctx.gpr[31];
}

[[noreturn]] void stop(HostCall &host, const AllegrexContext &ctx, const std::string &why)
{
    std::string text = "recompiled: " + why + " (pc=" + psprecomp::hex32(ctx.pc) + " ra=" +
                       psprecomp::hex32(ctx.gpr[31]) + " sp=" + psprecomp::hex32(ctx.gpr[29]);
    for (const auto &[name, r] : {std::pair{"v0", 2}, {"a0", 4}, {"a1", 5}, {"a2", 6}, {"s0", 16}, {"s1", 17}})
        text += std::string(" ") + name + "=" + psprecomp::hex32(ctx.gpr[static_cast<std::size_t>(r)]);
    host.stop(text + ")");
}

bool call_host_native(HostCall &host, AllegrexContext &ctx)
{
    for (const auto fn : g.host_natives) {
        if (ctx.pc != static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(fn))) continue;
        const std::uint32_t saved_sp = host.guest_sp;
        host.guest_sp = ctx.gpr[29];
        fn(ctx.gpr[4], ctx.gpr[5], ctx.gpr[6]);
        host.guest_sp = saved_sp;
        ctx.pc = ctx.gpr[31];
        return true;
    }
    return false;
}

void run(HostCall &host, AllegrexContext &ctx)
{
    while (ctx.pc != kReturnPc) {
        std::uint32_t pc = ctx.pc;
        Mode m = g.at(pc);
        if (m == Mode::None && (pc < g.lo || g.index(pc) >= g.mode.size())) {
            // A code pointer the loader or native code wrote is a native address.
            const std::uint32_t guest = gt_guest_for_native_fn(guest_words(pc));
            if (guest == 0u && call_host_native(host, ctx)) continue;
            if (guest == 0u) stop(host, ctx, "jump outside the guest code");
            ctx.pc = pc = guest;
            m = g.at(pc);
        }
        if (m == Mode::Import) {
            const std::uint32_t slot = g.fns[g.fn_at[g.index(pc)]].slot;
            for (std::uint32_t args = gt_native_imports[slot].code_args; args != 0u; args &= args - 1u) {
                std::uint32_t &a = ctx.gpr[4u + static_cast<std::uint32_t>(std::countr_zero(args))];
                a = gt_native_code_to_guest(a); // as the native shims pass it
            }
            host.import_from(slot, ctx);
            continue;
        }
        if (m == Mode::Native) {
            call_native(host, g.fns[g.fn_at[g.index(pc)]], ctx);
            continue;
        }
        if (g.check_pc != 0u) {
            g.check_pc = 0u;
            g.check->run(host, ctx, pc);
            g.checked_pc = pc;
        }
        std::string error;
        try {
            if (!g.code->dispatch(ctx)) error = "no recompiled code here";
        } catch (const std::exception &e) {
            error = e.what();
        }
        if (g.code->stopped()) error = g.code->stop_reason();
        if (!error.empty()) stop(host, ctx, error);
    }
}

// Generated function entry: true = leave the generated code with ctx.pc where run() goes on.
bool function_entry_hook(psprecomp::Runtime &rt, AllegrexContext &ctx, std::uint32_t pc)
{
    if (&rt != g.code) return false; // PSMF.PRX units run on the host's Runtime
    if (g.listener != nullptr) g.listener(rt, ctx, pc);
    const std::uint32_t i = g.index(pc);
    if (pc < g.lo || i >= g.mode.size()) return false;
    if (g.mode[i] == Mode::Recomp || g.mode[i] == Mode::RecompReached) {
        g.mode[i] = Mode::RecompReached;
        if (g.check != nullptr) {
            g.check->called(ctx, pc, false, 0u);
            if (g.checked_pc == pc) {
                g.checked_pc = 0u;
            } else if (g.check->due(pc)) {
                ctx.pc = g.check_pc = pc;
                return true;
            }
        }
    } else if (g.mode[i] == Mode::Native) {
        ctx.pc = pc;
        return true;
    }
    return false;
}

void loop_edge_hook(psprecomp::Runtime &rt, AllegrexContext &ctx)
{
    if (&rt == g.code) HostCall::current().loop_edge_from(ctx);
}

} // namespace

extern "C" GT_GUEST_ABI void gt_recomp_call(std::uint32_t guest, GtRecompCall *call)
{
    HostCall &host = HostCall::current();
    ++g.to_recomp;
    const std::uint32_t i = g.index(guest);
    if (g.mode[i] == Mode::Recomp) g.mode[i] = Mode::RecompReached;
    AllegrexContext ctx = host.cpu(); // gp, k0, fcr31, VFPU control
    std::uint32_t stack[kMaxStackArgs]{};
    std::uint32_t ngpr = 0, nxmm = 0, nstack = 0;
    std::uint32_t bad = 0; // argument registers a0.. that got a bad pointer; the caller may not use them
    PspArgs args;
    const Fn &fn = g.fns[g.fn_at[i]];
    const char *sig = signature(fn);
    const char ret = *sig == '!' ? *++sig : *sig;
    for (const char *t = sig + 1; *t != '\0'; ++t) {
        const bool fp = *t == 'f' || *t == 'd';
        const std::uint64_t raw = fp ? (nxmm < 8u ? call->xmm[nxmm++] : call->stack[nstack++])
                                     : (ngpr < 6u ? call->gpr[ngpr++] : call->stack[nstack++]);
        const std::uint64_t v = narrow(*t, raw);
        const bool wide = *t == 'l' || *t == 'd';
        std::uint32_t *w = *t == 'f' ? args.single(ctx, stack) : args.word(ctx, stack, wide ? 2u : 1u);
        w[0] = static_cast<std::uint32_t>(v);
        if (bad_pointer(*t, raw) && w >= &ctx.gpr[4] && w < &ctx.gpr[12]) bad |= 1u << (w - &ctx.gpr[4]);
        if (wide) w[1] = static_cast<std::uint32_t>(v >> 32u);
    }
    const std::uint32_t sp = (host.guest_sp - 4u * args.stack_words()) & ~15u;
    std::copy_n(stack, args.stack_words(), guest_words(sp));
    ctx.gpr[29] = sp;
    ctx.gpr[31] = kReturnPc;
    ctx.pc = guest;
    if (g.check != nullptr) g.check->called(ctx, guest, true, bad);
    run(host, ctx);
    if (ctx.gpr[29] != sp)
        stop(host, ctx, "function " + psprecomp::hex32(guest) + " returned with a moved stack pointer");
    if (ret == 'd') call->xmm0 = ctx.gpr[2] | static_cast<std::uint64_t>(ctx.gpr[3]) << 32u;
    else call->xmm0 = ctx.fpr_bits(0);
    call->rax = narrow(ret, ctx.gpr[2] | static_cast<std::uint64_t>(ctx.gpr[3]) << 32u);
}

RecompBridge::RecompBridge(psprecomp::Runtime &code)
{
    if (g.code != nullptr) throw psprecomp::Error("only one RecompBridge may exist");
    struct Range { std::uint32_t lo{0xFFFFFFFFu}, hi{}; } range;
    gt_native_fn_for_each([](const GtNativeFnEntry *e, void *user) {
        auto &r = *static_cast<Range *>(user);
        r.lo = std::min(r.lo, e->guest_va);
        r.hi = std::max(r.hi, e->guest_va);
    }, &range);
    if (range.hi < range.lo) throw psprecomp::Error("recomp bridge: the native function table is empty");
    g = State{};
    g.lo = range.lo;
    g.mode.assign(((range.hi - range.lo) >> 2u) + 1u, Mode::None);
    g.fn_at.assign(g.mode.size(), 0u);
    gt_native_fn_for_each([](const GtNativeFnEntry *e, void *) {
        const std::uint32_t i = g.index(e->guest_va);
        g.fn_at[i] = static_cast<std::uint32_t>(g.fns.size());
        g.mode[i] = Mode::Native;
        g.fns.push_back(Fn{e->native_fn, e->sig, 0u});
    }, nullptr);
    for (std::uint32_t s = 0; s < gt_native_import_count; ++s) {
        const std::uint32_t i = g.index(GT_GUEST_LOAD_BASE + gt_native_imports[s].stub_va);
        if (i >= g.mode.size() || g.mode[i] == Mode::None) continue; // tests register no imports
        g.mode[i] = Mode::Import;
        g.fns[g.fn_at[i]].slot = s;
    }
    g.code = &code;
    // Functions without a rewrite ('!' signature: a trap) can only run recompiled.
    for (std::size_t i = 0; i < g.mode.size(); ++i)
        if (g.mode[i] == Mode::Native && g.fns[g.fn_at[i]].sig != nullptr && *g.fns[g.fn_at[i]].sig == '!' &&
            code.has_function(g.lo + static_cast<std::uint32_t>(i) * 4u))
            g.mode[i] = Mode::Recomp;
    code.set_raw_hook_prologue(&function_entry_hook);
    psprecomp::set_runtime_starvation_hook(&loop_edge_hook, 2048u); // as gt_headless
}

RecompBridge::~RecompBridge()
{
    g.code->set_raw_hook_prologue(nullptr);
    psprecomp::set_runtime_starvation_hook(nullptr, 0u);
    g = State{};
}

void RecompBridge::select(const std::string &text)
{
    std::istringstream in(text);
    std::string line;
    const auto address = [&](const std::string &s) {
        std::size_t used = 0;
        std::uint32_t a = 0;
        try {
            a = static_cast<std::uint32_t>(std::stoul(s, &used, 16));
        } catch (const std::exception &) {
        }
        if (used == 0u || used != s.size()) throw psprecomp::Error("recomp list: bad line \"" + line + "\"");
        return a < GT_GUEST_LOAD_BASE ? GT_GUEST_VA(a) : a;
    };
    while (std::getline(in, line)) {
        std::string item = line.substr(0, line.find('#'));
        std::erase_if(item, [](unsigned char c) { return std::isspace(c) != 0; });
        if (item.empty()) continue;
        const bool native = item[0] == '!';
        if (native) item.erase(0, 1);
        std::uint32_t lo = g.lo, hi = g.lo + static_cast<std::uint32_t>(g.mode.size() - 1u) * 4u;
        const bool single = item != "all" && item.find('-') == std::string::npos;
        if (item != "all") {
            const std::size_t dash = item.find('-');
            lo = address(item.substr(0, dash));
            hi = single ? lo : address(item.substr(dash + 1u));
        }
        std::size_t changed = 0;
        for (std::uint32_t a = std::max(lo, g.lo); a <= hi && g.index(a) < g.mode.size(); a += 4u) {
            const std::uint32_t i = g.index(a);
            if (g.mode[i] != Mode::Native && g.mode[i] != Mode::Recomp) continue;
            const char *sig = g.fns[g.fn_at[i]].sig;
            const bool trap = sig != nullptr && *sig == '!';
            const bool can = g.code->has_function(a) &&
                             (sig == nullptr || std::strchr(sig, '?') == nullptr);
            if (native ? trap : !can) {
                if (single) throw psprecomp::Error("recomp list: " + psprecomp::hex32(a) + " cannot run " +
                                                   (native ? "native" : "recompiled"));
                continue;
            }
            g.mode[i] = native ? Mode::Native : Mode::Recomp;
            ++changed;
        }
        if (single && changed == 0u) throw psprecomp::Error("recomp list: no function at " + line);
    }
}

void RecompBridge::install(const GtGameImage *game)
{
    // Recompiled code gets pointers to string literals and tables of native code.
    const void *entry = nullptr;
    if (game != nullptr) {
        entry = game->recomp_entry;
        psprecomp::g_host_image_begin = GT_GAME_IMAGE_BASE;
        psprecomp::g_host_image_end = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(game->end));
    }
#ifndef _WIN32
    else {
        entry = reinterpret_cast<const void *>(&gt_recomp_entry);
        psprecomp::g_host_image_begin = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(__executable_start));
        psprecomp::g_host_image_end = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(::end));
    }
#endif
    constexpr std::uintptr_t page = 0x1000u;
    std::uintptr_t lo = ~std::uintptr_t{0}, hi = 0;
    std::vector<std::pair<std::uintptr_t, std::uint32_t>> targets;
    for (std::size_t i = 0; i < g.mode.size(); ++i) {
        if (g.mode[i] != Mode::Recomp) continue;
        const auto fn = reinterpret_cast<std::uintptr_t>(g.fns[g.fn_at[i]].native);
        targets.emplace_back(fn, g.lo + static_cast<std::uint32_t>(i) * 4u);
        lo = std::min(lo, fn & ~(page - 1u));
        hi = std::max(hi, (fn + kPatchSize + page - 1u) & ~(page - 1u));
    }
    if (targets.empty()) return;
    // The patch may only overwrite its function and the padding behind it. gcc -O2 aligns functions to 16
    // bytes, except those it takes for cold.
    std::vector<std::uintptr_t> starts;
    for (const Fn &f : g.fns) starts.push_back(reinterpret_cast<std::uintptr_t>(f.native));
    std::sort(starts.begin(), starts.end());
    for (const auto &[fn, guest] : targets)
        if (const auto next = std::upper_bound(starts.begin(), starts.end(), fn);
            (fn & 15u) != 0u && next != starts.end() && *next - fn < kPatchSize)
            throw psprecomp::Error("recomp bridge: no room to patch the native function of " + psprecomp::hex32(guest));
    if (gt_code_writable(reinterpret_cast<void *>(lo), hi - lo, 1) != 0)
        throw psprecomp::Error("recomp bridge: cannot patch the native code");
    for (const auto &[fn, guest] : targets) {
        auto *p = reinterpret_cast<std::uint8_t *>(fn);
        Fn &chosen = g.fns[g.fn_at[g.index(guest)]];
        std::memcpy(chosen.body.data(), p, kPatchSize);
        const std::int32_t rel = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(entry) -
                                                           (fn + kPatchSize));
        p[0] = 0x41u; // mov r11d, imm32
        p[1] = 0xBBu;
        std::memcpy(p + 2, &guest, 4);
        p[6] = 0xE9u; // jmp rel32
        std::memcpy(p + 7, &rel, 4);
    }
    (void)gt_code_writable(reinterpret_cast<void *>(lo), hi - lo, 0);
}

RecompBridge::Stats RecompBridge::stats() const noexcept
{
    Stats s;
    s.to_recomp = g.to_recomp;
    s.to_native = g.to_native;
    for (const Mode m : g.mode) {
        s.functions += m == Mode::Native || m == Mode::Recomp || m == Mode::RecompReached;
        s.selected += m == Mode::Recomp || m == Mode::RecompReached;
        s.reached += m == Mode::RecompReached;
    }
    return s;
}

std::vector<std::uint32_t> RecompBridge::reached() const
{
    std::vector<std::uint32_t> out;
    for (std::size_t i = 0; i < g.mode.size(); ++i)
        if (g.mode[i] == Mode::RecompReached)
            out.push_back(g.lo + static_cast<std::uint32_t>(i) * 4u - GT_GUEST_LOAD_BASE);
    return out;
}

bool RecompBridge::runs_recompiled(std::uint32_t guest) const
{
    const Mode m = g.at(guest);
    return m == Mode::Recomp || m == Mode::RecompReached;
}

void RecompBridge::add_host_native(void (*fn)(std::uint32_t, std::uint32_t, std::uint32_t))
{
    g.host_natives.push_back(fn);
}

void RecompBridge::set_entry_listener(void (*listener)(psprecomp::Runtime &, AllegrexContext &, std::uint32_t))
{
    g.listener = listener;
}

void set_entry_check(const EntryCheck *check) noexcept
{
    g.check = check;
}

void run_to_return(HostCall &host, AllegrexContext &ctx, std::uint32_t guest, bool native)
{
    const Fn &fn = g.fns[g.fn_at[g.index(guest)]];
    if (native) {
        constexpr std::uintptr_t page = 0x1000u;
        const auto at = reinterpret_cast<std::uintptr_t>(fn.native);
        void *lo = reinterpret_cast<void *>(at & ~(page - 1u));
        if (gt_code_writable(lo, 2u * page, 1) != 0) stop(host, ctx, "cannot restore the native body");
        std::memcpy(reinterpret_cast<void *>(at), fn.body.data(), kPatchSize);
        (void)gt_code_writable(lo, 2u * page, 0);
        call_native(host, fn, ctx);
        return;
    }
    const std::uint32_t ra = ctx.gpr[31];
    ctx.gpr[31] = kReturnPc;
    ctx.pc = guest;
    run(host, ctx);
    ctx.pc = ctx.gpr[31] = ra;
}

const char *native_signature(std::uint32_t guest) noexcept
{
    const Mode m = g.at(guest);
    if (m != Mode::Native && m != Mode::Recomp && m != Mode::RecompReached) return "";
    const char *sig = g.fns[g.fn_at[g.index(guest)]].sig;
    return sig == nullptr || *sig == '!' || std::strchr(sig, '?') != nullptr ? "" : sig;
}

std::uintptr_t redirect_guest_code_jump(std::uintptr_t pc, std::uint64_t *r11) noexcept
{
    if (g.code == nullptr || pc > 0xFFFFFFFFu) return 0u;
    const auto guest = static_cast<std::uint32_t>(pc);
    if (g.at(guest) == Mode::None) return 0u;
    // A chosen function's native entry is patched, so its native address serves both cases.
    *r11 = guest;
    return reinterpret_cast<std::uintptr_t>(g.fns[g.fn_at[g.index(guest)]].native);
}

} // namespace gt::native
