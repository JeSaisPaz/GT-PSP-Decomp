// Fatal-signal report: see crash_report.hpp. The handler runs on its own stack (guest code runs on
// fiber stacks in the arena, which may be the broken thing) and uses write(2) for its text; the log
// write, the trace flush and the backtrace are best effort.
#include "crash_report.hpp"

#include "core/core.hpp"
#include "gt_arena.h"
#include "gt_native_fn.h"
#include "native_host.hpp"
#include "recomp_bridge.hpp"

#include <algorithm>
#include <cerrno>
#include <csignal>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <csetjmp>
#include <execinfo.h>
#include <sys/uio.h>
#include <sys/wait.h>
#include <ucontext.h>
#include <unistd.h>
#include <vector>

extern "C" char __executable_start[]; // linker-defined bounds of the (non-PIE) image's code
extern "C" char etext[];

namespace gt::native {
namespace {

struct FnStart {
    std::uintptr_t native;
    std::uint32_t guest;
};

constexpr int kMaxFrames = 48;
// A frame this far above its nearest table entry is in code the table does not cover (host runtime).
constexpr std::uintptr_t kMaxFnSpan = 0x10000u;

std::vector<FnStart> g_fn_starts; // ascending native address
volatile sig_atomic_t g_in_report = 0;
volatile sig_atomic_t g_unwinding = 0; // backtrace() running: a fault in it returns to the report
sigjmp_buf g_unwind_escape;
char g_exe[1024];
char g_addr2line[1024];
alignas(16) unsigned char g_alt_stack[1u << 18];

void write_all(int fd, const char *p, std::size_t n)
{
    while (n != 0u) {
        const ssize_t w = ::write(fd, p, n);
        if (w < 0 && errno == EINTR) continue;
        if (w <= 0) return;
        p += w;
        n -= static_cast<std::size_t>(w);
    }
}

void hex_to(char *out, std::uint64_t v) // "0x..." NUL-terminated, at most 19 bytes
{
    char tmp[16];
    int i = 0;
    do {
        tmp[i++] = "0123456789abcdef"[v & 15u];
        v >>= 4u;
    } while (v != 0u);
    *out++ = '0';
    *out++ = 'x';
    while (i > 0) *out++ = tmp[--i];
    *out = '\0';
}

// One report line: stderr and the run log.
class Line {
public:
    Line &s(const char *t)
    {
        while (*t != '\0' && n_ < sizeof buf_ - 1u) buf_[n_++] = *t++;
        return *this;
    }
    Line &x(std::uint64_t v)
    {
        char h[20];
        hex_to(h, v);
        return s(h);
    }
    Line &d(std::int64_t v)
    {
        char tmp[21];
        int i = 0;
        std::uint64_t u = v < 0 ? 0u - static_cast<std::uint64_t>(v) : static_cast<std::uint64_t>(v);
        do {
            tmp[i++] = static_cast<char>('0' + u % 10u);
            u /= 10u;
        } while (u != 0u);
        if (v < 0) s("-");
        while (i > 0 && n_ < sizeof buf_ - 1u) buf_[n_++] = tmp[--i];
        return *this;
    }
    void end()
    {
        buf_[n_++] = '\n';
        write_all(STDERR_FILENO, buf_, n_);
        if (gt::core::g_log) gt::core::g_log.write(buf_, static_cast<std::streamsize>(n_));
        n_ = 0;
    }

private:
    char buf_[2048];
    std::size_t n_ = 0;
};

const char *signal_name(int sig)
{
    switch (sig) {
    case SIGSEGV: return "SIGSEGV";
    case SIGBUS: return "SIGBUS";
    case SIGILL: return "SIGILL";
    case SIGFPE: return "SIGFPE";
    case SIGABRT: return "SIGABRT";
    default: return "signal";
    }
}

const char *fault_region(std::uintptr_t a)
{
    if (a >= GT_ARENA_BASE && a - GT_ARENA_BASE < gt_arena_size()) return "inside the guest arena";
    if (a < 0x1000u) return "null page";
    if (a < GT_ARENA_BASE) return "below the guest arena (host image)";
    if (a <= 0xFFFFFFFFu) return "below 4 GiB, outside the arena (truncated host pointer?)";
    return "above 4 GiB (host pointer)";
}

// " guest 0x08xxxxxx (elf 0x...) +off" when pc lies in a function of the guest->native table.
void guest_of(Line &l, std::uintptr_t pc)
{
    const auto it = std::upper_bound(g_fn_starts.begin(), g_fn_starts.end(), pc,
                                     [](std::uintptr_t a, const FnStart &f) { return a < f.native; });
    if (it == g_fn_starts.begin()) return;
    const FnStart &f = *(it - 1);
    if (pc - f.native >= kMaxFnSpan) return;
    l.s("  guest ").x(f.guest).s(" (elf ").x(f.guest - GT_GUEST_LOAD_BASE).s(") +").x(pc - f.native);
}

// addr2line -f -i -p -C -e <exe> <addrs...>, its output copied to stderr and the run log.
void symbolize(char (*addrs)[20], int count)
{
    const char *argv[kMaxFrames + 8];
    int argc = 0;
    for (const char *a : {"addr2line", "-f", "-i", "-p", "-C", "-e"}) argv[argc++] = a;
    argv[argc++] = g_exe;
    for (int i = 0; i < count; ++i) argv[argc++] = addrs[i];
    argv[argc] = nullptr;
    Line cmd;
    cmd.s("[crash] symbolize:");
    for (int i = 0; i < argc; ++i) cmd.s(" ").s(argv[i]);
    cmd.end();
    if (g_addr2line[0] == '\0') return;
    int fds[2];
    if (::pipe(fds) != 0) return;
    const pid_t pid = ::vfork(); // no atfork handlers: the crash may hold the malloc lock
    if (pid == 0) {
        ::dup2(fds[1], STDOUT_FILENO);
        ::close(fds[0]);
        ::execv(g_addr2line, const_cast<char *const *>(argv));
        ::_exit(127);
    }
    ::close(fds[1]);
    if (pid > 0) {
        char buf[4096];
        for (;;) {
            const ssize_t r = ::read(fds[0], buf, sizeof buf);
            if (r < 0 && errno == EINTR) continue;
            if (r <= 0) break;
            write_all(STDERR_FILENO, buf, static_cast<std::size_t>(r));
            if (gt::core::g_log) gt::core::g_log.write(buf, r);
        }
        int status = 0;
        while (::waitpid(pid, &status, 0) < 0 && errno == EINTR) {}
    }
    ::close(fds[0]);
}

void flush_outputs()
{
    if (gt::core::g_trace) gt::core::g_trace->flush();
    if (gt::core::g_log) gt::core::g_log.flush();
}

void finish(int sig)
{
    flush_outputs();
    ::_exit(128 + sig);
}

bool read_self(std::uintptr_t addr, void *buf, std::size_t len) // EFAULT instead of a signal
{
    iovec local{buf, len};
    iovec remote{reinterpret_cast<void *>(addr), len};
    return ::process_vm_readv(::getpid(), &local, 1, &remote, 1, 0) == static_cast<ssize_t>(len);
}

// Words on the faulting stack that point just past a call instruction of the image: the call chain
// when the unwinder cannot follow it (a frame overwritten by a native object larger than its
// guest-sized buffer). Stale words from returned calls may appear too. A guest fiber's scan stops
// at the top of its stack slot.
int scan_stack(std::uintptr_t rsp, std::uintptr_t *out, int max)
{
    std::uintptr_t hi = rsp + 0x8000u;
    if (rsp >= kFiberStackBase && rsp < kFiberStackEnd)
        hi = std::min<std::uintptr_t>(
            hi, kFiberStackBase + ((rsp - kFiberStackBase) / kFiberStackSize + 1u) * kFiberStackSize);
    const auto text_lo = reinterpret_cast<std::uintptr_t>(__executable_start) + 8u;
    const auto text_hi = reinterpret_cast<std::uintptr_t>(etext);
    std::uint64_t words[512];
    int n = 0;
    for (std::uintptr_t at = rsp & ~std::uintptr_t{7}; at < hi && n < max; at += sizeof words) {
        const std::size_t len = std::min<std::uintptr_t>(sizeof words, hi - at) & ~std::size_t{7};
        if (len == 0u || !read_self(at, words, len)) break;
        for (std::size_t i = 0; i < len / 8u && n < max; ++i) {
            if (words[i] < text_lo || words[i] >= text_hi) continue;
            const auto *c = reinterpret_cast<const unsigned char *>(words[i]);
            if (c[-5] == 0xE8u || c[-2] == 0xFFu || c[-3] == 0xFFu || c[-6] == 0xFFu || c[-7] == 0xFFu)
                out[n++] = words[i];
        }
    }
    return n;
}

void on_fatal(int sig, siginfo_t *si, void *ucv)
{
    auto *uc = static_cast<ucontext_t *>(ucv);
    if (sig == SIGSEGV) {
        // Hybrid runs: native code called a guest code address (guest RAM is not executable).
        std::uint64_t r11 = 0;
        const auto pc = static_cast<std::uintptr_t>(uc->uc_mcontext.gregs[REG_RIP]);
        if (const std::uintptr_t to = redirect_guest_code_jump(pc, &r11); to != 0u) {
            uc->uc_mcontext.gregs[REG_RIP] = static_cast<greg_t>(to);
            uc->uc_mcontext.gregs[REG_R11] = static_cast<greg_t>(r11);
            return;
        }
    }
    const auto rip = static_cast<std::uintptr_t>(uc->uc_mcontext.gregs[REG_RIP]);
    const auto fault = reinterpret_cast<std::uintptr_t>(si->si_addr);
    Line l;
    if (g_in_report != 0) { // SA_NODEFER: a fault inside the report itself
        if (g_unwinding != 0) {
            g_unwinding = 0;
            siglongjmp(g_unwind_escape, 1);
        }
        l.s("[crash] ").s(signal_name(sig)).s(" inside the crash report: fault=").x(fault).s(" rip=").x(rip);
        Dl_info info{};
        if (::dladdr(reinterpret_cast<void *>(rip), &info) != 0 && info.dli_fname != nullptr)
            l.s(" (").s(info.dli_fname).s("+").x(rip - reinterpret_cast<std::uintptr_t>(info.dli_fbase)).s(")");
        l.end();
        finish(sig);
    }
    g_in_report = 1;
    l.s("[crash] ").s(signal_name(sig)).s(" code=").d(si->si_code).s(" fault=").x(fault).s(" (")
        .s(fault_region(fault)).s(")").end();
    l.s("[crash] rip=").x(rip);
    guest_of(l, rip);
    l.s(" rsp=").x(static_cast<std::uint64_t>(uc->uc_mcontext.gregs[REG_RSP]))
        .s(" rbp=").x(static_cast<std::uint64_t>(uc->uc_mcontext.gregs[REG_RBP])).end();
    l.s("[crash] guest thread uid=").d(gt::core::g_threads.current_uid)
        .s(" t_us=").d(static_cast<std::int64_t>(gt::core::g_virtual_time_ns / 1000u)).end();
    flush_outputs(); // before anything below can fault

    // Frames from the faulting function down (the handler and the signal trampoline skipped).
    std::uintptr_t pcs[kMaxFrames];
    volatile int count = 0;
    if (sigsetjmp(g_unwind_escape, 1) == 0) {
        void *frames[kMaxFrames];
        g_unwinding = 1;
        const int n = ::backtrace(frames, kMaxFrames);
        g_unwinding = 0;
        int first = -1;
        for (int i = 0; i < n && first < 0; ++i)
            if (reinterpret_cast<std::uintptr_t>(frames[i]) == rip) first = i;
        int c = 0;
        for (int i = first < 0 ? n : first; i < n; ++i) pcs[c++] = reinterpret_cast<std::uintptr_t>(frames[i]);
        count = c;
    }
    const char *how = "backtrace";
    if (count < 2) { // also after a jump to where no code is
        how = "stack scan (the unwinder cannot walk this stack: overwritten frame?)";
        pcs[0] = rip;
        count = 1 + scan_stack(static_cast<std::uintptr_t>(uc->uc_mcontext.gregs[REG_RSP]), pcs + 1, kMaxFrames - 1);
    }
    l.s("[crash] frames by ").s(how).s(":").end();
    char addrs[kMaxFrames][20];
    for (int i = 0; i < count; ++i) {
        l.s("[crash] #").d(i).s(" ").x(pcs[i]);
        guest_of(l, pcs[i]);
        l.end();
        hex_to(addrs[i], i == 0 ? pcs[i] : pcs[i] - 1u); // return address -> the call instruction
    }
    symbolize(addrs, count);
    finish(sig);
}

} // namespace

void install_crash_report()
{
    const ssize_t len = ::readlink("/proc/self/exe", g_exe, sizeof g_exe - 1u);
    g_exe[len > 0 ? len : 0] = '\0';
    if (const char *path = std::getenv("PATH")) {
        for (const char *p = path; *p != '\0';) {
            const char *colon = std::strchr(p, ':');
            const std::size_t dir = colon != nullptr ? static_cast<std::size_t>(colon - p) : std::strlen(p);
            if (dir != 0u && dir + sizeof "/addr2line" < sizeof g_addr2line) {
                std::memcpy(g_addr2line, p, dir);
                std::memcpy(g_addr2line + dir, "/addr2line", sizeof "/addr2line");
                if (::access(g_addr2line, X_OK) == 0) break;
            }
            g_addr2line[0] = '\0';
            p += dir + (colon != nullptr ? 1u : 0u);
        }
    }
    void *warm[2];
    (void)::backtrace(warm, 2); // the first call loads libgcc_s (allocates): not in the handler

    stack_t ss{};
    ss.ss_sp = g_alt_stack;
    ss.ss_size = sizeof g_alt_stack;
    ::sigaltstack(&ss, nullptr);
    struct sigaction sa{};
    sa.sa_sigaction = &on_fatal;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK | SA_NODEFER;
    sigemptyset(&sa.sa_mask);
    for (const int sig : {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGABRT}) ::sigaction(sig, &sa, nullptr);
}

void index_crash_report_functions()
{
    g_fn_starts.clear();
    g_fn_starts.reserve(gt_native_fn_count());
    gt_native_fn_for_each(
        [](const GtNativeFnEntry *e, void *) {
            g_fn_starts.push_back(FnStart{reinterpret_cast<std::uintptr_t>(e->native_fn), e->guest_va});
        },
        nullptr);
    std::sort(g_fn_starts.begin(), g_fn_starts.end(),
              [](const FnStart &a, const FnStart &b) { return a.native < b.native; });
}

} // namespace gt::native
