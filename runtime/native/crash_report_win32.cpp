// Crash report on Windows: see crash_report.hpp. The game's code has no unwind information, so Windows cannot walk
// out of it to an ordinary handler: a vectored handler, which runs first and on the faulting stack, reports faults on
// guest threads (their stacks are in the arena). Faults elsewhere may belong to a library that handles them itself;
// those reach the last-chance filter.
#include "crash_report.hpp"

#include "core/core.hpp"
#include "gt_arena.h"
#include "gt_native_fn.h"
#include "recomp_bridge.hpp"

#include <windows.h>

#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

namespace gt::native {
namespace {

struct FnStart {
    std::uintptr_t native;
    std::uint32_t guest;
};
std::vector<FnStart> g_fn_starts; // ascending native address
bool g_in_report;

std::string where(std::uintptr_t pc)
{
    char text[MAX_PATH + 64];
    const auto it = std::upper_bound(g_fn_starts.begin(), g_fn_starts.end(), pc,
                                     [](std::uintptr_t a, const FnStart &f) { return a < f.native; });
    if (it != g_fn_starts.begin() && pc - (it - 1)->native < 0x10000u) {
        std::snprintf(text, sizeof text, "0x%llx  guest 0x%08x (elf 0x%x) +0x%llx", static_cast<unsigned long long>(pc),
                      (it - 1)->guest, (it - 1)->guest - GT_GUEST_LOAD_BASE, static_cast<unsigned long long>(pc - (it - 1)->native));
        return text;
    }
    HMODULE module = nullptr;
    char name[MAX_PATH] = "?";
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCSTR>(pc), &module) != 0)
        GetModuleFileNameA(module, name, sizeof name);
    std::snprintf(text, sizeof text, "0x%llx  %s+0x%llx", static_cast<unsigned long long>(pc), name,
                  static_cast<unsigned long long>(pc - reinterpret_cast<std::uintptr_t>(module)));
    return text;
}

void line(const std::string &text)
{
    std::fprintf(stderr, "[crash] %s\n", text.c_str());
    if (gt::core::g_log) gt::core::g_log << "[crash] " << text << '\n';
}

[[noreturn]] void report(const EXCEPTION_POINTERS *info)
{
    const auto &record = *info->ExceptionRecord;
    const auto &cpu = *info->ContextRecord;
    if (!g_in_report) { // a fault in the report itself only ends the process
        g_in_report = true;
        if (gt::core::g_trace) gt::core::g_trace->flush();
        char text[160];
        std::snprintf(text, sizeof text, "exception 0x%08lx fault=0x%llx rsp=0x%llx rbp=0x%llx", record.ExceptionCode,
                      static_cast<unsigned long long>(record.NumberParameters >= 2u ? record.ExceptionInformation[1] : 0u), cpu.Rsp, cpu.Rbp);
        line(text);
        line("rip=" + where(cpu.Rip));
        line("guest thread uid=" + std::to_string(gt::core::g_threads.current_uid) +
             " t_us=" + std::to_string(gt::core::g_virtual_time_ns / 1000u));
        // Without unwind information: the words on the stack that point just past a call in the game's code.
        MEMORY_BASIC_INFORMATION stack{};
        VirtualQuery(reinterpret_cast<const void *>(cpu.Rsp), &stack, sizeof stack);
        const auto end = std::min<std::uintptr_t>(cpu.Rsp + 0x4000u, reinterpret_cast<std::uintptr_t>(stack.BaseAddress) + stack.RegionSize);
        int found = 0;
        for (std::uintptr_t at = cpu.Rsp & ~std::uintptr_t{7}; at + 8u <= end && found < 24 && stack.State == MEM_COMMIT; at += 8u) {
            const std::uintptr_t word = *reinterpret_cast<const std::uintptr_t *>(at);
            if (g_fn_starts.empty() || word <= g_fn_starts.front().native || word > g_fn_starts.back().native + 0x1000u) continue;
            const auto *code = reinterpret_cast<const unsigned char *>(word);
            if (code[-5] == 0xE8u || code[-2] == 0xFFu || code[-3] == 0xFFu || code[-6] == 0xFFu || code[-7] == 0xFFu)
                line("stack #" + std::to_string(found++) + " " + where(word));
        }
        if (gt::core::g_log) gt::core::g_log.flush();
    }
    std::fflush(stderr);
    TerminateProcess(GetCurrentProcess(), record.ExceptionCode);
    __builtin_unreachable();
}

LONG CALLBACK on_exception(EXCEPTION_POINTERS *info)
{
    const DWORD code = info->ExceptionRecord->ExceptionCode;
    if (code == EXCEPTION_ACCESS_VIOLATION) {
        // Hybrid runs: native code called a guest code address (guest RAM is not executable).
        std::uint64_t r11 = 0;
        if (const std::uintptr_t to = redirect_guest_code_jump(info->ContextRecord->Rip, &r11); to != 0u) {
            info->ContextRecord->Rip = to;
            info->ContextRecord->R11 = r11;
            return EXCEPTION_CONTINUE_EXECUTION;
        }
    }
    const bool fault = code == EXCEPTION_ACCESS_VIOLATION || code == EXCEPTION_ILLEGAL_INSTRUCTION || code == EXCEPTION_IN_PAGE_ERROR ||
                       code == EXCEPTION_INT_DIVIDE_BY_ZERO || code == EXCEPTION_STACK_OVERFLOW || code == EXCEPTION_PRIV_INSTRUCTION;
    const std::uintptr_t sp = info->ContextRecord->Rsp;
    if (fault && sp >= GT_ARENA_BASE && sp - GT_ARENA_BASE < gt_arena_size()) report(info);
    return EXCEPTION_CONTINUE_SEARCH;
}

LONG WINAPI on_unhandled(EXCEPTION_POINTERS *info)
{
    report(info);
}

} // namespace

void install_crash_report()
{
    AddVectoredExceptionHandler(1, on_exception);
    SetUnhandledExceptionFilter(on_unhandled);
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
    std::sort(g_fn_starts.begin(), g_fn_starts.end(), [](const FnStart &a, const FnStart &b) { return a.native < b.native; });
}

} // namespace gt::native
