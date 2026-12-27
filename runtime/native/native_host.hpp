// Native host: runs HLE imports and guest threads for native code (runtime/native, G2).
//
// Imports: a shim call becomes, on the host, exactly what a recompiled import-stub dispatch does:
// the arguments go into the current thread's context (a0..t3), ra is kNativeResumePc, pc is the
// stub's guest address, and Runtime::invoke_import_cached runs the registered HLE function (with
// the gt::core::hle_register trace hook when a trace is open). The HLE code is unchanged.
//
// Threads: every guest thread runs on its own fiber (gt_fiber.h) whose stack is in the guest arena.
// The HLE keeps scheduling as it does for the recompiled build: a blocking import saves the caller's
// context (pc = ra = kNativeResumePc) and loads another thread's into rt.cpu(). The host loop then
// dispatches rt.cpu().pc the way Runtime::run would:
//   kNativeResumePc      resume that thread's fiber, parked in its import call, with v0/v1
//   0x0 / 0x4 / 0xC      the runtime trampolines (thread return, callback return, deferred HLE)
//   guest code address   call the native function (gt_native_fn_for_guest) on that thread's fiber:
//                        a thread entry, or an interrupt handler / callback / deferred HLE op nested
//                        on top of the thread's parked import call; on return pc = the call's ra.
// HLE code that calls guest code synchronously (Runtime::invoke_isolated_aot: vblank sub-handlers,
// alarms, sceKernelCheckCallback) reaches native code through register_native_functions().
#pragma once

#include "psprecomp/elf32.hpp"
#include "psprecomp/runtime.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace gt::core {
struct LwMutexState;
}

namespace gt::native {

// Return address handed to the HLE for a native import call. A thread context whose pc is this
// value is parked inside a native import call. Distinct from the runtime trampolines (0x0, 0x4,
// 0x8 guest-call trap, 0xC) and from guest code.
inline constexpr std::uint32_t kNativeResumePc = 0x00000010u;

// Fiber stacks: the unused guest kernel window below the user partition. It is inside the HLE RAM
// window, so pointers to native locals pass HLE range checks, and outside the trace RAM hash
// (gt::trace::kRamHashBase = 0x08800000) and the user heap, so guest heap layout is unchanged.
// Native frames do not fit PSP-sized guest stacks (the root thread has 0x400 bytes).
inline constexpr std::uint32_t kFiberStackBase = 0x08100000u;
inline constexpr std::uint32_t kFiberStackEnd = 0x08800000u;
inline constexpr std::uint32_t kFiberStackSize = 0x20000u; // 128 KiB: 56 fibers

struct HostFiber;

// The guest call running on the current fiber, as recomp_bridge.cpp needs it.
struct HostCall {
    std::uint32_t guest_sp{}; // guest stack pointer below which recompiled code called next may push

    // The running guest fiber; aborts on the host stack (no guest code runs there).
    static HostCall &current();
    // The scheduler's context of the running thread: valid until the fiber parks.
    psprecomp::AllegrexContext &cpu() noexcept { return *cpu_; }
    // An import called by recompiled code: every register goes to the HLE and back. ctx returns to its ra.
    void import_from(std::uint32_t slot, psprecomp::AllegrexContext &ctx);
    // Scheduler boundary of a loop back-edge in recompiled code.
    void loop_edge_from(psprecomp::AllegrexContext &ctx);
    // Runs work on the host's own stack (not guest memory) and returns when it is done.
    void on_host(const std::function<void()> &work);
    // Stops the guest and parks the fiber for good.
    [[noreturn]] void stop(const std::string &reason);

protected:
    psprecomp::AllegrexContext *cpu_{};
};

class NativeHost {
public:
    explicit NativeHost(psprecomp::Runtime &rt);
    ~NativeHost();
    NativeHost(const NativeHost &) = delete;
    NativeHost &operator=(const NativeHost &) = delete;

    static NativeHost *current() noexcept;
    psprecomp::Runtime &runtime() noexcept { return rt_; }

    // Runs the guest from rt.cpu() on gt::core::g_threads.current_uid until rt.stopped().
    void run();

    // Shim entry (gt_native_import_call). On a guest fiber the call is handed to the host loop; on
    // the host itself (no fiber running) it runs directly and must not switch guest threads.
    std::uint64_t import_call(std::uint32_t slot, const std::uint32_t *regs, std::uint32_t nregs);

    // gt_native_poll(): counts a back-edge of the running guest fiber; every 2048 it parks the fiber
    // and the host runs loop_edge(). No-op on the host stack and inside nested guest calls.
    static void loop_edge_from_fiber();

    // gt_native_trap(): a native call reached code that has no rewrite (build_link.py
    // --trap-unresolved). Stops the guest and parks the fiber for good, so the run ends normally
    // (log, trace and stats flushed) instead of aborting.
    [[noreturn]] static void trap_from_fiber(const char *symbol);

    // Virtual-time stop (gt_native --stop-at-us), checked at import and loop-edge boundaries.
    void set_stop_at_us(std::uint64_t us) noexcept { stop_at_us_ = us; }
    // Loop-edge boundaries without an import that count as a wait. Recompiled code also counts its computing
    // loops: a reference run needs a value that no computation reaches, or it takes guest time that native code does not.
    void set_wait_edges(std::uint32_t n) noexcept { wait_edges_ = n; }

    // Runs native `fn` with ctx's a0..t3 on a fiber for HLE code calling guest code synchronously;
    // sets v0/v1 and pc = ra. Imports inside run inline and must not switch threads.
    void call_sync(const void *fn, psprecomp::AllegrexContext &ctx);

    struct Stats {
        std::uint64_t imports{};
        std::uint64_t calls{};
        std::uint64_t switches{};
        std::uint64_t loop_edges{}; // loop-edge boundaries run for GT_POLL()
        std::size_t fibers_peak{};
    };
    const Stats &stats() const noexcept { return stats_; }
    std::size_t live_fibers() const noexcept;

private:
    void step(psprecomp::AllegrexContext &ctx);
    void resume(HostFiber &f, psprecomp::AllegrexContext &ctx);
    void perform_import(std::uint32_t slot, const std::uint32_t *regs, std::uint32_t nregs,
                        psprecomp::AllegrexContext &ctx);
    void boundary(psprecomp::AllegrexContext &ctx);
    bool short_import(std::uint32_t slot, const std::uint32_t *regs, std::uint32_t &value);
    void loop_edge(psprecomp::AllegrexContext &ctx);
    void check_stop();
    HostFiber *new_fiber(std::int32_t uid);
    void free_fiber(HostFiber *f);
    void reap();

    psprecomp::Runtime &rt_;
    std::unordered_map<std::int32_t, HostFiber *> threads_;
    std::uint64_t turn_{};  // counts how often a fiber was let on
    // What short_import() knows in the turn short_turn_: until when nothing is due, and the last mutex.
    std::uint64_t short_turn_{}, short_until_{};
    std::uint32_t short_workarea_{};
    core::LwMutexState *short_mutex_{};
    std::vector<HostFiber *> sync_idle_;
    std::vector<std::unique_ptr<HostFiber>> fibers_; // owns every live fiber
    std::vector<bool> slot_used_;
    enum class Short : std::uint8_t { No, Lock, Unlock, Suspend, Resume };
    std::vector<Short> short_; // by import slot
    std::uint64_t stop_at_us_{};
    std::uint32_t edges_since_import_{};
    std::uint32_t wait_edges_{4096u};
    Stats stats_{};
};

// Native function for a code address the HLE holds: a guest function entry (via the guest->native
// table) or an already-native function address. nullptr if neither.
const void *resolve_native_code(std::uint32_t code);

// Registers the synchronous-call trampoline at every guest->native table entry (guest VA and native
// address) so Runtime::has_function / invoke_isolated_aot reach native code.
void register_native_functions(psprecomp::Runtime &rt);

// Throws psprecomp::Error unless gt_native_imports[] (tools/native/imports.json) lists the EBOOT's
// imports in the same order with the same NIDs and stub addresses.
void verify_import_table(const std::vector<psprecomp::PspImport> &elf_imports,
                         std::uint32_t load_base = psprecomp::kDefaultPspUserLoadBase);

// Registers a logging stub returning 0 for every import (as gt_headless does), through
// gt::core::hle_register so the trace hook applies; gt::hle::register_all then overrides the
// implemented ones. Call after opening the trace (if any).
void register_import_stubs(psprecomp::Runtime &rt);

} // namespace gt::native
