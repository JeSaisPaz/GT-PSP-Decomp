// Native host: see native_host.hpp.
#include "native_host.hpp"

#include "core/core.hpp"
#include "gt_arena.h"
#include "gt_fiber.h"
#include "gt_native_fn.h"
#include "gt_native_hle.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <string>

namespace gt::native {

// One fiber: a guest thread's, or one lent to a synchronous call. Messages go both ways through
// the record; the fiber always switches back to the host (gt_fiber_main), which reads to_host.
struct HostFiber : HostCall {
    enum class ToFiber : std::uint8_t { Call, ImportReturn };
    enum class ToHost : std::uint8_t { ImportCall, Returned, LoopEdge, HostWork };

    gt_fiber *fiber{};
    std::int32_t uid{}; // guest thread uid, or kSyncUid
    std::size_t slot{};
    std::uint32_t stack_lo{};
    ToFiber to_fiber{ToFiber::Call};
    ToHost to_host{ToHost::Returned};
    const void *call_fn{};
    std::uint32_t args[8]{};
    std::uint32_t call_sp{};              // guest stack pointer of that call
    std::uint32_t import_slot{};
    std::uint32_t regs[8]{};
    std::uint32_t nregs{};                // kRegsInContext: recompiled code set the whole context
    const std::function<void()> *work{};  // HostWork
    std::uint64_t value{};                // v1:v0 of an import (to the fiber) or of a call (to the host)
    std::uint32_t import_depth{};         // import calls this fiber is parked in (host side)
    std::uint32_t loop_edges{};           // GT_POLL() back-edges since the last loop-edge boundary
    struct Return { std::uint32_t ra, sp; };
    std::vector<Return> returns; // guest return address and stack pointer of each nested Call (host side)

    void set_cpu(psprecomp::AllegrexContext &ctx) noexcept { cpu_ = &ctx; }
};

namespace {
constexpr std::int32_t kSyncUid = std::numeric_limits<std::int32_t>::min();
constexpr std::uint32_t kLoopEdgeBudget = 2048u; // back-edges per boundary, as lcs-recomp's local_transfers
constexpr std::uint32_t kRegsInContext = ~0u;
constexpr std::uint32_t kCanaryWords = 16u;
constexpr std::uint32_t kCanary = 0x6E615447u; // "GTan"

NativeHost *g_host = nullptr;
std::uint64_t call_cost() { return gt::core::g_clock_stands ? 0u : gt::core::kDispatchChargeNs + gt::core::kImportChargeNs; }
HostFiber *g_running = nullptr; // fiber executing native guest code now; nullptr on the host

// Generic call of a native guest function with the eight PSP argument registers, zero-extended:
// x86-64 callers clean up the stack, so a callee that takes fewer (or pointer) parameters reads
// exactly the values the guest registers held. v0 is the low word of the result, v1 the high word
// (meaningful for 64-bit returns only).
using NativeFn8 = GT_GUEST_ABI std::uint64_t (*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t,
                                    std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t);

std::uint64_t call_native(HostFiber &f)
{
    const auto fn = reinterpret_cast<NativeFn8>(const_cast<void *>(f.call_fn));
    const std::uint32_t outer_sp = f.guest_sp;
    f.guest_sp = f.call_sp;
    const std::uint64_t v = fn(f.args[0], f.args[1], f.args[2], f.args[3], f.args[4], f.args[5], f.args[6], f.args[7]);
    f.guest_sp = outer_sp;
    return v;
}

void yield_to_host()
{
    gt_fiber_switch(gt_fiber_main());
}

// Parks the fiber in an import or loop-edge boundary until the host resumes it. Guest code the HLE
// runs on this thread first (interrupt handler, callback, deferred HLE op) nests on top of this
// frame, like the guest's sp-lowered call.
void park(HostFiber &f)
{
    for (;;) {
        yield_to_host();
        if (f.to_fiber == HostFiber::ToFiber::ImportReturn) return;
        f.value = call_native(f);
        f.to_host = HostFiber::ToHost::Returned;
    }
}

void fiber_main(void *arg)
{
    auto *f = static_cast<HostFiber *>(arg);
    for (;;) {
        f->value = call_native(*f);
        f->to_host = HostFiber::ToHost::Returned;
        yield_to_host(); // the host hands the next Call (sync fibers are reused) or destroys us
    }
}

std::uint64_t result(const psprecomp::AllegrexContext &ctx)
{
    return static_cast<std::uint64_t>(ctx.gpr[2]) | (static_cast<std::uint64_t>(ctx.gpr[3]) << 32u);
}

std::uint32_t *stack_words(std::uint32_t guest)
{
    return reinterpret_cast<std::uint32_t *>(static_cast<std::uintptr_t>(guest));
}

void native_isolated_trampoline(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx)
{
    NativeHost *host = NativeHost::current();
    const void *fn = resolve_native_code(ctx.pc);
    if (host == nullptr || fn == nullptr) {
        rt.stop("native: no native function for synchronous guest call at " + psprecomp::hex32(ctx.pc));
        ctx.pc = ctx.gpr[31];
        return;
    }
    host->call_sync(fn, ctx);
}
} // namespace

NativeHost::NativeHost(psprecomp::Runtime &rt) : rt_(rt)
{
    if (g_host != nullptr) throw psprecomp::Error("only one NativeHost may exist");
    slot_used_.assign((kFiberStackEnd - kFiberStackBase) / kFiberStackSize, false);
    g_host = this;
    gt::core::g_code_address_to_guest = &gt_native_code_to_guest;
    gt_fiber_main();
    short_.resize(gt_native_import_count, Short::No);
    for (std::uint32_t i = 0; i < gt_native_import_count; ++i) {
        const GtNativeImport &imp = gt_native_imports[i];
        if (std::strcmp(imp.library, "Kernel_Library") != 0) continue;
        short_[i] = imp.nid == 0xBEA46419u   ? Short::Lock
                    : imp.nid == 0x15B6446Bu ? Short::Unlock
                    : imp.nid == 0x092968F4u ? Short::Suspend
                    : imp.nid == 0x5F10D406u ? Short::Resume
                                             : Short::No;
    }
}

NativeHost::~NativeHost()
{
    for (auto &f : fibers_) gt_fiber_destroy(f->fiber);
    g_host = nullptr;
    gt::core::g_code_address_to_guest = nullptr;
}

NativeHost *NativeHost::current() noexcept
{
    return g_host;
}

std::size_t NativeHost::live_fibers() const noexcept
{
    return fibers_.size();
}

HostFiber *NativeHost::new_fiber(std::int32_t uid)
{
    // Fibers need the arena-backed Runtime: their stacks are guest memory.
    if (rt_.memory().ram_view().data() != reinterpret_cast<const std::uint8_t *>(static_cast<std::uintptr_t>(GT_ARENA_BASE)))
        return nullptr;
    const auto free_slot = std::find(slot_used_.begin(), slot_used_.end(), false);
    if (free_slot == slot_used_.end()) return nullptr;
    auto f = std::make_unique<HostFiber>();
    f->uid = uid;
    f->slot = static_cast<std::size_t>(free_slot - slot_used_.begin());
    f->stack_lo = kFiberStackBase + static_cast<std::uint32_t>(f->slot) * kFiberStackSize;
    std::fill_n(stack_words(f->stack_lo), kCanaryWords, kCanary);
    f->fiber = gt_fiber_create(stack_words(f->stack_lo), kFiberStackSize, &fiber_main, f.get());
    if (f->fiber == nullptr) return nullptr;
    *free_slot = true;
    fibers_.push_back(std::move(f));
    stats_.fibers_peak = std::max(stats_.fibers_peak, fibers_.size());
    return fibers_.back().get();
}

void NativeHost::free_fiber(HostFiber *f)
{
    gt_fiber_destroy(f->fiber);
    slot_used_[f->slot] = false;
    const auto it = std::find_if(fibers_.begin(), fibers_.end(), [f](const auto &p) { return p.get() == f; });
    if (it != fibers_.end()) fibers_.erase(it);
}

// Fibers of completed or deleted threads are parked for good (in their exit import, or after the
// entry returned); their stacks hold nothing that needs unwinding.
void NativeHost::reap()
{
    for (auto it = threads_.begin(); it != threads_.end();) {
        const auto t = gt::core::g_threads.threads.find(it->first);
        if (t != gt::core::g_threads.threads.end() && t->second.state != gt::core::ThreadState::Completed) {
            ++it;
            continue;
        }
        free_fiber(it->second);
        it = threads_.erase(it);
    }
}

void NativeHost::resume(HostFiber &f, psprecomp::AllegrexContext &ctx)
{
    f.set_cpu(ctx);
    HostFiber *const prev = g_running;
    g_running = &f;
    ++turn_;
    gt_fiber_switch(f.fiber);
    while (f.to_host == HostFiber::ToHost::HostWork) {
        (*f.work)();
        ++turn_;
        gt_fiber_switch(f.fiber);
    }
    g_running = prev;
    ++stats_.switches;
    const std::uint32_t *canary = stack_words(f.stack_lo);
    if (!std::all_of(canary, canary + kCanaryWords, [](std::uint32_t w) { return w == kCanary; }))
        rt_.stop("native: fiber stack overflow (thread " + std::to_string(f.uid) + ")");
}

void NativeHost::run()
{
    psprecomp::AllegrexContext &ctx = rt_.cpu();
    while (!rt_.stopped()) {
        reap();
        step(ctx);
    }
}

void NativeHost::step(psprecomp::AllegrexContext &ctx)
{
    const std::uint32_t pc = ctx.pc;
    const std::int32_t uid = gt::core::g_threads.current_uid;
    HostFiber *f = nullptr;
    if (pc == kNativeResumePc) {
        const auto it = threads_.find(uid);
        if (it == threads_.end() || it->second->import_depth == 0u) {
            rt_.stop("native: thread " + std::to_string(uid) + " has no parked import call to resume");
            return;
        }
        f = it->second;
        --f->import_depth;
        f->value = result(ctx);
        f->to_fiber = HostFiber::ToFiber::ImportReturn;
    } else if (pc < 0x100u) {
        // Runtime trampolines registered by boot_kernel: 0x0 thread return, 0x4 callback return,
        // 0xC deferred HLE.
        if (!rt_.invoke_isolated_aot(pc, ctx)) rt_.stop("native: no runtime function at " + psprecomp::hex32(pc));
        return;
    } else {
        const void *fn = resolve_native_code(pc);
        if (fn == nullptr) {
            rt_.stop("native: no native function for guest pc " + psprecomp::hex32(pc) + " (thread " +
                     std::to_string(uid) + ")");
            return;
        }
        const auto it = threads_.find(uid);
        f = it != threads_.end() ? it->second : nullptr;
        if (f == nullptr) {
            f = new_fiber(uid);
            if (f == nullptr) {
                rt_.stop("native: no fiber stack left for thread " + std::to_string(uid));
                return;
            }
            threads_.emplace(uid, f);
        }
        f->returns.push_back({ctx.gpr[31], ctx.gpr[29]});
        f->call_fn = fn;
        f->call_sp = ctx.gpr[29];
        for (std::uint32_t i = 0; i < 8u; ++i) f->args[i] = ctx.gpr[4u + i];
        f->to_fiber = HostFiber::ToFiber::Call;
        ++stats_.calls;
    }
    resume(*f, ctx);
    if (rt_.stopped()) return;
    if (f->to_host == HostFiber::ToHost::Returned) {
        if (f->returns.empty()) {
            rt_.stop("native: unbalanced return on thread " + std::to_string(uid));
            return;
        }
        ctx.pc = f->returns.back().ra;
        ctx.gpr[29] = f->returns.back().sp;
        f->returns.pop_back();
        ctx.set_gpr(2, static_cast<std::uint32_t>(f->value));
        ctx.set_gpr(3, static_cast<std::uint32_t>(f->value >> 32u));
        return;
    }
    ++f->import_depth; // an import or a loop-edge boundary parks the fiber until ctx resumes it
    if (f->to_host == HostFiber::ToHost::LoopEdge) {
        ctx.pc = kNativeResumePc;
        loop_edge(ctx);
        return;
    }
    perform_import(f->import_slot, f->regs, f->nregs, ctx);
    boundary(ctx);
}

void NativeHost::perform_import(std::uint32_t slot, const std::uint32_t *regs, std::uint32_t nregs,
                                psprecomp::AllegrexContext &ctx)
{
    if (rt_.stopped()) return;
    if (slot >= gt_native_import_count) {
        rt_.stop("native: import slot " + std::to_string(slot) + " out of range");
        return;
    }
    const GtNativeImport &imp = gt_native_imports[slot];
    if (nregs != kRegsInContext)
        for (std::uint32_t i = 0; i < 8u; ++i) ctx.gpr[4u + i] = i < nregs ? regs[i] : 0u;
    const std::uint32_t import_pc = GT_GUEST_LOAD_BASE + imp.stub_va;
    ctx.gpr[31] = kNativeResumePc;
    ctx.pc = import_pc;
    const auto token = psprecomp::capture_runtime_execution_context();
    rt_.invoke_import_cached(slot, imp.library, imp.nid, ctx);
    // Same epilogue as a generated import wrapper: an unchanged context returns to ra.
    if (!rt_.stopped() && psprecomp::runtime_execution_context_matches(token) && ctx.pc == import_pc)
        ctx.pc = kNativeResumePc;
}

// The recompiled build's post-dispatch hook, applied at the import boundary, where native code meets the
// scheduler. Guest time does not depend on the host, so a run repeats exactly.
void NativeHost::boundary(psprecomp::AllegrexContext &ctx)
{
    ++stats_.imports;
    if (rt_.stopped()) return;
    edges_since_import_ = 0u;
    gt::core::charge_and_preempt(rt_, ctx, call_cost());
    check_stop();
}

// The recompiled build's loop back-edge rule (lcs-recomp patch 0200 + gt::core::scheduler_starvation_hook):
// guest time, which fires due vblanks, alarms and interrupt handlers, then preemption. Only once a loop has
// clearly become a wait: native code polls at other places than recompiled code, and a run must take the
// same path whichever functions run recompiled.
void NativeHost::loop_edge(psprecomp::AllegrexContext &ctx)
{
    ++stats_.loop_edges;
    if (rt_.stopped() || ++edges_since_import_ < wait_edges_) return;
    gt::core::scheduler_starvation_hook(rt_, ctx);
    check_stop();
    if (gt::core::g_wall_limit > 0.0 && (stats_.loop_edges & 0x3FFu) == 0u &&
        std::chrono::duration<double>(std::chrono::steady_clock::now() - gt::core::g_wall_start).count() >=
            gt::core::g_wall_limit)
        rt_.stop("wall-clock limit reached at a loop edge");
}

void NativeHost::check_stop()
{
    if (stop_at_us_ == 0u || rt_.stopped()) return;
    const std::uint64_t now_us = gt::core::virtual_time_us();
    if (now_us < stop_at_us_) return;
    gt::core::log_line("[stop] reached virtual stop at " + std::to_string(now_us) + " us");
    rt_.stop("virtual stop reached at " + std::to_string(now_us) + " us");
}

void NativeHost::trap_from_fiber(const char *symbol)
{
    HostFiber *const f = g_running;
    if (f == nullptr) {
        std::fprintf(stderr, "gt_native: unresolved rewrite symbol %s called\n", symbol);
        std::abort();
    }
    f->stop(std::string("native: unresolved rewrite symbol ") + symbol + " called (thread " +
            std::to_string(f->uid) + ")");
}

void NativeHost::loop_edge_from_fiber()
{
    HostFiber *const f = g_running;
    // Host stack, synchronous calls and guest code nested in an import (interrupt handlers) never
    // yield here, like lcs-recomp's loop_edge() inside isolated AOT calls.
    if (f == nullptr || f->uid == kSyncUid || f->import_depth != 0u) return;
    if (++f->loop_edges < kLoopEdgeBudget) return;
    f->loop_edges = 0u;
    f->cpu().gpr[29] = f->guest_sp;
    f->to_host = HostFiber::ToHost::LoopEdge;
    park(*f);
}

// The game's heap locks a mutex around every malloc and free, its reference counts are changed with the interrupts
// off, and its script engine does little else. When nobody else holds or waits for the mutex, such a call changes only
// its own state and the time: that is done here, on the fiber. Whatever could run other guest code or switch threads
// (an event that is due, a better thread that is ready, a second owner) and every run that writes its imports down
// goes the long way: false. What these calls do otherwise is in hle/threadman.cpp and hle/kernel_library.cpp.
bool NativeHost::short_import(std::uint32_t slot, const std::uint32_t *regs, std::uint32_t &value)
{
    using namespace gt::core;
    static const bool written_down =
        std::getenv("GT_RECENT_HLE") != nullptr || std::getenv("PSPRECOMP_HLE_HISTOGRAM") != nullptr;
    if (written_down || g_trace || rt_.stopped()) return false;
    // Only the long way changes the threads, the events and the mutexes: what is read of them holds until then.
    const std::int32_t uid = g_threads.current_uid;
    if (short_turn_ != turn_) {
        short_turn_ = turn_;
        short_mutex_ = nullptr;
        short_until_ = std::min({g_next_vblank_ns, next_alarm_ns(), g_next_wake_ns});
        const std::uint32_t own = thread_priority(uid);
        for (const Continuation &c : g_threads.continuations)
            if (thread_priority(c.uid) < own) short_until_ = 0u;
    }
    const std::uint64_t now = g_virtual_time_ns + call_cost();
    if (now >= short_until_) return false;
    if (stop_at_us_ != 0u && now / 1000u >= stop_at_us_) return false;
    if (g_wall_limit > 0.0 && ((g_dispatch_count + 1u) & 0x3FFu) == 0u) return false;

    const Short kind = short_[slot];
    value = 0u;
    if (kind == Short::Suspend) {
        value = g_interrupts_suspended ? 0u : 1u;
        g_interrupts_suspended = true;
    } else if (kind == Short::Resume) {
        g_interrupts_suspended = (regs[0] & 1u) == 0u;
    } else {
        if (short_mutex_ == nullptr || short_workarea_ != regs[0]) {
            const auto mutex = g_lwmux.muxes.find(regs[0]);
            if (mutex == g_lwmux.muxes.end()) return false;
            short_workarea_ = regs[0];
            short_mutex_ = &mutex->second;
        }
        LwMutexState &m = *short_mutex_;
        const auto count = static_cast<std::int32_t>(regs[1] != 0u ? regs[1] : 1u);
        if (!m.waiters.empty()) return false;
        if (kind == Short::Lock) {
            if (m.lock_level != 0 && (m.lock_thread != uid || (m.attr & 0x200u) == 0u)) return false;
            m.lock_level += count;
            m.lock_thread = uid;
        } else {
            if (m.lock_level <= 0 || m.lock_thread != uid) return false;
            if ((m.lock_level -= count) <= 0) {
                m.lock_level = 0;
                m.lock_thread = 0;
            }
        }
        // The game's copy of what changed (write_lw_workarea); its memory is the process's own here.
        auto *const copy = reinterpret_cast<std::int32_t *>(static_cast<std::uintptr_t>(m.workarea));
        copy[0] = m.lock_level;
        copy[1] = m.lock_thread;
    }
    g_virtual_time_ns = now;
    ++g_dispatch_count;
    ++stats_.imports;
    edges_since_import_ = 0u;
    return true;
}

std::uint64_t NativeHost::import_call(std::uint32_t slot, const std::uint32_t *regs, std::uint32_t nregs)
{
    HostFiber *const f = g_running;
    if (f == nullptr) {
        // Direct call from the host stack (tests, boot code): no thread may switch.
        psprecomp::AllegrexContext &ctx = rt_.cpu();
        try {
            perform_import(slot, regs, nregs, ctx);
        } catch (const std::exception &e) {
            rt_.stop(std::string("native: ") + gt_native_imports[slot].name + " threw: " + e.what());
            return 0u;
        }
        if (!rt_.stopped() && ctx.pc != kNativeResumePc)
            rt_.stop(std::string("native: ") + gt_native_imports[slot].name +
                     " switched guest threads outside the native scheduler");
        return result(ctx);
    }
    if (std::uint32_t value; short_[slot] != Short::No && f->uid != kSyncUid && f->import_depth == 0u &&
                             short_import(slot, regs, value))
        return value;
    f->import_slot = slot;
    f->nregs = std::min(nregs, 8u);
    std::copy_n(regs, f->nregs, f->regs);
    f->cpu().gpr[29] = f->guest_sp;
    f->to_host = HostFiber::ToHost::ImportCall;
    park(*f);
    return f->value;
}

HostCall &HostCall::current()
{
    if (g_running == nullptr) {
        std::fprintf(stderr, "gt_native: recompiled guest code called on the host stack\n");
        std::abort();
    }
    return *g_running;
}

void HostCall::import_from(std::uint32_t slot, psprecomp::AllegrexContext &ctx)
{
    auto &f = static_cast<HostFiber &>(*this);
    const std::uint32_t ra = ctx.gpr[31];
    *cpu_ = ctx;
    f.import_slot = slot;
    f.nregs = kRegsInContext;
    f.to_host = HostFiber::ToHost::ImportCall;
    park(f);
    ctx = *cpu_;
    ctx.gpr[31] = ra;
    ctx.pc = ra;
}

void HostCall::loop_edge_from(psprecomp::AllegrexContext &ctx)
{
    auto &f = static_cast<HostFiber &>(*this);
    if (f.uid == kSyncUid || f.import_depth != 0u) return; // as loop_edge_from_fiber
    *cpu_ = ctx; // the stack pointer interrupt handlers run below
    f.to_host = HostFiber::ToHost::LoopEdge;
    park(f);
}

void HostCall::on_host(const std::function<void()> &work)
{
    auto &f = static_cast<HostFiber &>(*this);
    f.work = &work;
    f.to_host = HostFiber::ToHost::HostWork;
    yield_to_host();
}

void HostCall::stop(const std::string &reason)
{
    NativeHost::current()->runtime().stop(reason);
    static_cast<HostFiber *>(this)->to_host = HostFiber::ToHost::Returned; // not a stale HostWork
    for (;;) yield_to_host(); // the host loop ends on stopped(); this fiber is never resumed
}

void NativeHost::call_sync(const void *fn, psprecomp::AllegrexContext &ctx)
{
    HostFiber *f = nullptr;
    if (!sync_idle_.empty()) {
        f = sync_idle_.back();
        sync_idle_.pop_back();
    } else {
        f = new_fiber(kSyncUid);
    }
    if (f == nullptr) {
        rt_.stop("native: no fiber stack left for a synchronous guest call");
        ctx.pc = ctx.gpr[31];
        return;
    }
    const std::uint32_t ra = ctx.gpr[31];
    f->call_fn = fn;
    f->call_sp = ctx.gpr[29];
    for (std::uint32_t i = 0; i < 8u; ++i) f->args[i] = ctx.gpr[4u + i];
    f->to_fiber = HostFiber::ToFiber::Call;
    ++stats_.calls;
    for (;;) {
        resume(*f, ctx);
        if (!rt_.stopped() && f->to_host == HostFiber::ToHost::Returned) {
            ctx.set_gpr(2, static_cast<std::uint32_t>(f->value));
            ctx.set_gpr(3, static_cast<std::uint32_t>(f->value >> 32u));
            ctx.pc = ra;
            sync_idle_.push_back(f);
            return;
        }
        const std::uint32_t slot = f->import_slot;
        const auto token = psprecomp::capture_runtime_execution_context();
        if (!rt_.stopped()) perform_import(slot, f->regs, f->nregs, ctx);
        if (!rt_.stopped() && (ctx.pc != kNativeResumePc || !psprecomp::runtime_execution_context_matches(token)))
            rt_.stop(std::string("native: ") + gt_native_imports[slot].name +
                     " blocked inside a synchronous guest call");
        if (rt_.stopped()) {
            free_fiber(f); // parked mid-call: discard
            ctx.pc = ra;
            return;
        }
        f->value = result(ctx);
        f->to_fiber = HostFiber::ToFiber::ImportReturn;
    }
}

const void *resolve_native_code(std::uint32_t code)
{
    if (const void *fn = gt_native_fn_for_guest(code)) return fn;
    const void *native = reinterpret_cast<const void *>(static_cast<std::uintptr_t>(code));
    return gt_guest_for_native_fn(native) != 0u ? native : nullptr;
}

void register_native_functions(psprecomp::Runtime &rt)
{
    gt_native_fn_for_each(
        [](const GtNativeFnEntry *e, void *user) {
            auto &r = *static_cast<psprecomp::Runtime *>(user);
            r.register_function(e->guest_va, &native_isolated_trampoline, "native");
            r.register_function(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(e->native_fn)),
                                &native_isolated_trampoline, "native");
        },
        &rt);
}

void verify_import_table(const std::vector<psprecomp::PspImport> &elf_imports, std::uint32_t load_base)
{
    if (elf_imports.size() != gt_native_import_count)
        throw psprecomp::Error("native import table has " + std::to_string(gt_native_import_count) +
                               " entries, EBOOT has " + std::to_string(elf_imports.size()));
    for (std::size_t i = 0; i < elf_imports.size(); ++i) {
        const auto &e = elf_imports[i];
        const GtNativeImport &n = gt_native_imports[i];
        if (e.nid != n.nid || e.library != n.library || e.stub_address != load_base + n.stub_va)
            throw psprecomp::Error("native import slot " + std::to_string(i) + " (" + n.name +
                                   ") does not match the EBOOT import " + e.library + "::" +
                                   psprecomp::hex32(e.nid) + " at " + psprecomp::hex32(e.stub_address));
    }
}

#include "import_policy.inc"

const GtImportPolicy *import_policy_for(const GtNativeImport &imp)
{
    for (const auto &p : kGtImportPolicies)
        if (p.nid == imp.nid && std::strcmp(p.library, imp.library) == 0) return &p;
    return nullptr;
}

void register_import_stubs(psprecomp::Runtime &rt)
{
    for (const auto &e : kGtImportNames)
        gt::core::g_import_name_map[std::string(e.lib) + "|" + gt::core::hex32(e.nid)] = e.name;
    for (std::uint32_t i = 0; i < gt_native_import_count; ++i) {
        const GtNativeImport &imp = gt_native_imports[i];
        std::string key = std::string(imp.library) + "::" + gt::core::hex32(imp.nid);
        if (const GtImportPolicy *policy = import_policy_for(imp)) {
            const std::uint32_t ret = policy->ret;
            const char *note = policy->note;
            gt::core::hle_register(rt, imp.library, imp.nid,
                [key, ret, note](psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
                    if (gt::core::g_seen_unimplemented.insert(key).second)
                        gt::core::log_line("[import-policy] " + key + " -> " + std::to_string(ret) + " (" + note + ")");
                    ctx.set_gpr(2, ret);
                });
        } else {
            // Implemented imports are overridden by gt::hle::register_all after this; reaching this
            // handler means an import has neither HLE nor an explicit policy entry.
            gt::core::hle_register(rt, imp.library, imp.nid,
                [key](psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
                    if (gt::core::g_seen_unimplemented.insert(key).second)
                        gt::core::log_line("[unimplemented-no-policy] " + key + " a0=" + gt::core::hex32(ctx.gpr[4]) +
                                           " a1=" + gt::core::hex32(ctx.gpr[5]) + " a2=" + gt::core::hex32(ctx.gpr[6]) +
                                           " a3=" + gt::core::hex32(ctx.gpr[7]));
                    ctx.set_gpr(2, 0x8002013Au);
                });
        }
    }
    static_assert(sizeof(kGtImportPolicies) / sizeof(kGtImportPolicies[0]) == 106,
                  "one explicit policy entry per unimplemented EBOOT import");
}

} // namespace gt::native

extern "C" GT_GUEST_ABI std::uint64_t gt_native_import_call(std::uint32_t slot, const std::uint32_t *regs, std::uint32_t nregs)
{
    gt::native::NativeHost *host = gt::native::NativeHost::current();
    if (host == nullptr) {
        std::fprintf(stderr, "gt_native_import_call(slot %u) before the native host exists\n", slot);
        std::abort();
    }
    return host->import_call(slot, regs, nregs);
}

extern "C" GT_GUEST_ABI void gt_native_poll(void)
{
    gt::native::NativeHost::loop_edge_from_fiber();
}

extern "C" GT_GUEST_ABI void gt_native_trap(const char *symbol)
{
    gt::native::NativeHost::trap_from_fiber(symbol);
}

extern "C" GT_GUEST_ABI std::uint32_t *gt_native_k0(void)
{
    const auto &threads = gt::core::g_threads.threads;
    const auto it = threads.find(gt::core::g_threads.current_uid);
    return it == threads.end() ? nullptr
                               : reinterpret_cast<std::uint32_t *>(static_cast<std::uintptr_t>(it->second.kernel_context));
}

extern "C" GT_GUEST_ABI std::uint32_t gt_native_sp(void)
{
    return gt::native::HostCall::current().guest_sp;
}
