#include "hle/hle.hpp"
namespace gt::hle {
void register_threadman(psprecomp::Runtime &rt) {
    using namespace gt::core;
    auto reg = [&rt](std::string lib, std::uint32_t nid,
                     std::function<void(psprecomp::Runtime &, psprecomp::AllegrexContext &)> fn) {
        gt::core::hle_register(rt, std::move(lib), nid, std::move(fn));
    };
        // ---------- HLE: ThreadMan ----------
        reg("ThreadManForUser", 0x446D8DE6u, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string name = ctx.gpr[4] != 0u ? rt.memory().read_c_string(ctx.gpr[4], 128u) : "unnamed";
            const std::uint32_t requested_stack = ctx.gpr[7];
            if (requested_stack < 0x200u) { ctx.set_gpr(2, 0x80020194u); return; }
            const std::uint32_t stack_size = (requested_stack + 0xFFu) & ~0xFFu;
            std::uint32_t bottom = 0, top = 0;
            if (!allocate_thread_stack(stack_size, bottom, top) || !rt.memory().contains(bottom, stack_size)) {
                log_line("[thread] create fail \"" + name + "\" stack=" + hex32(stack_size));
                ctx.set_gpr(2, 0x80020190u);
                return;
            }
            ThreadRecord rec{};
            rec.name = name;
            rec.entry = ctx.gpr[5];
            rec.priority = ctx.gpr[6];
            rec.stack_size = stack_size;
            rec.attributes = ctx.gpr[8];
            rec.stack_top = top;
            rec.stack_bottom = bottom;
            rec.kernel_context = top - 0x100u;
            rec.state = ThreadState::Created;
            const std::int32_t uid = static_cast<std::int32_t>(alloc_kernel_uid());
            rt.memory().zero(rec.kernel_context, 0x100u);
            std::memset(rt.memory().raw_pointer(bottom, stack_size - 0x100u), 0xFF, stack_size - 0x100u);
            rt.memory().store32(bottom, static_cast<std::uint32_t>(uid));
            rt.memory().store32(rec.kernel_context + 0xC0u, static_cast<std::uint32_t>(uid));
            rt.memory().store32(rec.kernel_context + 0xC8u, bottom);
            rt.memory().store32(rec.kernel_context + 0xF8u, 0xFFFFFFFFu);
            rt.memory().store32(rec.kernel_context + 0xFCu, 0xFFFFFFFFu);
            g_threads.threads.emplace(uid, std::move(rec));
            log_line("[thread] create uid=" + std::to_string(uid) + " name=" + name +
                     " entry=" + hex32(ctx.gpr[5]) + " prio=" + std::to_string(ctx.gpr[6]) +
                     " stack=" + hex32(stack_size) + " bottom=" + hex32(bottom) +
                     " top=" + hex32(top) + " kctx=" + hex32(rec.kernel_context));
            ctx.set_gpr(2, static_cast<std::uint32_t>(uid));
        });
        reg("ThreadManForUser", 0xF475845Du, [](Runtime &rt, AllegrexContext &ctx) {
            const auto uid = static_cast<std::int32_t>(ctx.gpr[4]);
            auto it = g_threads.threads.find(uid);
            if (it == g_threads.threads.end() || it->second.state != ThreadState::Created) {
                ctx.set_gpr(2, 0x80020198u);
                return;
            }
            ThreadRecord &t = it->second;
            const std::uint32_t arg_size = ctx.gpr[5];
            const std::uint32_t arg_ptr = ctx.gpr[6];
            log_line("[thread] start uid=" + std::to_string(uid) + " name=" + t.name +
                     " arglen=" + hex32(arg_size) + " argp=" + hex32(arg_ptr) +
                     " stack_bottom=" + hex32(t.stack_bottom) + " stack_top=" + hex32(t.stack_top));
            std::uint32_t sp = t.kernel_context;
            AllegrexContext next{};
            if (arg_ptr != 0u && arg_size != 0u) {
                const std::uint32_t aligned_args = (arg_size + 0xFu) & ~0xFu;
                if (sp < t.stack_bottom + aligned_args + 64u || !rt.memory().contains(arg_ptr, arg_size)) {
                    ctx.set_gpr(2, 0x800200D3u);
                    return;
                }
                sp -= aligned_args;
                std::vector<std::uint8_t> args(arg_size);
                rt.memory().copy_out(arg_ptr, args);
                rt.memory().copy_in(sp, args);
                next.set_gpr(4, arg_size);
                next.set_gpr(5, sp);
            } else {
                next.set_gpr(4, 0u);
                next.set_gpr(5, 0u);
            }
            sp -= 64u;
            next.set_gpr(26, t.kernel_context);
            next.set_gpr(28, ctx.gpr[28]);
            next.set_gpr(29, sp);
            next.set_gpr(30, sp);
            next.set_gpr(31, 0u);
            next.pc = t.entry;
            log_line("[thread] start uid=" + std::to_string(uid) + " name=" + t.name +
                     " entry=" + hex32(t.entry) + " prio=" + std::to_string(t.priority));
            const std::int32_t caller = g_threads.current_uid;
            // Hardware (note 57): only a STRICTLY higher-priority child runs
            // before StartThread returns; equal/lower children go READY at the
            // back of their queue.
            if (t.priority < thread_priority(caller)) {
                AllegrexContext saved = ctx;
                saved.set_gpr(2, 0u);
                saved.pc = ctx.gpr[31];
                enqueue_continuation(uid, next);
                enqueue_continuation(caller, saved);
                (void)activate_next_thread(rt, ctx, "thread-start");
            } else {
                enqueue_continuation(uid, next);
                ctx.set_gpr(2, 0u);
            }
        });
        reg("ThreadManForUser", 0x293B45B8u, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, static_cast<std::uint32_t>(g_threads.current_uid));
        });
        reg("ThreadManForUser", 0x369ED59Du, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, static_cast<std::uint32_t>(virtual_time_us()));
        });
        reg("ThreadManForUser", 0x82BC5777u, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, static_cast<std::uint32_t>(virtual_time_us()));
            ctx.set_gpr(3, static_cast<std::uint32_t>(virtual_time_us() >> 32u));
        });
        reg("ThreadManForUser", 0x809CE29Bu, [](Runtime &rt, AllegrexContext &ctx) {
            complete_current_thread(rt, ctx);
        });
        reg("ThreadManForUser", 0xAA73C935u, [](Runtime &rt, AllegrexContext &ctx) {
            complete_current_thread(rt, ctx);
        });
        reg("ThreadManForUser", 0xCEADEB47u, [](Runtime &rt, AllegrexContext &ctx) {
            if (!delay_current_thread(rt, ctx, ctx.gpr[4])) return;
        });
        reg("ThreadManForUser", 0x68DA9E36u, [](Runtime &rt, AllegrexContext &ctx) {
            if (!delay_current_thread(rt, ctx, ctx.gpr[4])) return;
        });
        reg("ThreadManForUser", 0x9ACE131Eu, [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_threads.threads.find(g_threads.current_uid);
            if (it == g_threads.threads.end()) return;
            if (it->second.wakeup_count != 0u) { --it->second.wakeup_count; ctx.set_gpr(2, 0u); return; }
            it->second.state = ThreadState::Sleeping;
            it->second.suspended = wait_context(ctx, 0u);
            (void)activate_next_thread(rt, ctx, "sleep");
        });
        reg("ThreadManForUser", 0x82826F70u, [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_threads.threads.find(g_threads.current_uid);
            if (it == g_threads.threads.end()) return;
            if (it->second.wakeup_count != 0u) { --it->second.wakeup_count; ctx.set_gpr(2, 0u); return; }
            it->second.state = ThreadState::Sleeping;
            it->second.suspended = wait_context(ctx, 0u);
            (void)activate_next_thread(rt, ctx, "sleep-cb");
        });
        reg("ThreadManForUser", 0xD59EAD2Fu, [](Runtime &rt, AllegrexContext &ctx) {
            const std::int32_t uid = static_cast<std::int32_t>(ctx.gpr[4]);
            if (uid == g_threads.current_uid) { ctx.set_gpr(2, 0x80020197u); return; }
            auto it = g_threads.threads.find(uid);
            if (it == g_threads.threads.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            bool woke = false;
            if (it->second.state == ThreadState::Sleeping) {
                enqueue_continuation(it->first, it->second.suspended);
                woke = true;
            } else ++it->second.wakeup_count;
            ctx.set_gpr(2, 0u);
            // PPSSPP hleReSchedule: a woken strictly-better-priority thread
            // preempts the caller immediately.
            if (woke) preempt_current_if_better(rt, ctx, "wakeup-thread");
        });
        reg("ThreadManForUser", 0x278C0DF5u, [](Runtime &rt, AllegrexContext &ctx) {
            const auto target = static_cast<std::int32_t>(ctx.gpr[4]);
            auto it = g_threads.threads.find(target);
            if (it == g_threads.threads.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            if (it->second.state == ThreadState::Completed) { ctx.set_gpr(2, 0u); return; }
            g_threads.waiters_end[target].push_back({g_threads.current_uid, wait_context(ctx, 0u), 0});
            if (auto cur = g_threads.threads.find(g_threads.current_uid); cur != g_threads.threads.end()) {
                cur->second.state = ThreadState::Waiting;
            }
            (void)activate_next_thread(rt, ctx, "wait-thread-end");
        });
        reg("ThreadManForUser", 0x383F7BCCu, [](Runtime &rt, AllegrexContext &ctx) {
            const auto uid = static_cast<std::int32_t>(ctx.gpr[4]);
            auto it = g_threads.threads.find(uid);
            if (it == g_threads.threads.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            if (uid == g_threads.current_uid) { complete_current_thread(rt, ctx); return; }
            g_threads.threads.erase(it);
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0x9FA03CD3u, [](Runtime &, AllegrexContext &ctx) {
            const auto uid = static_cast<std::int32_t>(ctx.gpr[4]);
            if (uid == g_threads.current_uid) { ctx.set_gpr(2, 0x800201A4u); return; }
            g_threads.threads.erase(uid);
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0x94AA61EEu, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, thread_priority(g_threads.current_uid));
        });
        reg("ThreadManForUser", 0x52089CA1u, [](Runtime &, AllegrexContext &ctx) {
            auto it = g_threads.threads.find(static_cast<std::int32_t>(ctx.gpr[4]));
            ctx.set_gpr(2, it == g_threads.threads.end() ? 0u : (it->second.stack_top - it->second.stack_bottom));
        });
        reg("ThreadManForUser", 0x17C1684Eu, [](Runtime &rt, AllegrexContext &ctx) {
            const std::int32_t requested = static_cast<std::int32_t>(ctx.gpr[4]);
            const std::int32_t uid = requested == 0 ? g_threads.current_uid : requested;
            const auto it = g_threads.threads.find(uid);
            if (it == g_threads.threads.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            const std::uint32_t info = ctx.gpr[5];
            if (info == 0u || !rt.memory().contains(info, 0x68u)) { ctx.set_gpr(2, 0x800200D3u); return; }
            const std::uint32_t size = std::min<std::uint32_t>(rt.memory().load32(info), 0x68u);
            if (size < 0x54u) { ctx.set_gpr(2, 0x800200D2u); return; }
            const ThreadRecord &t = it->second;
            std::uint32_t status = 0x10u;
            switch (t.state) {
            case ThreadState::Running: status = 0x01u; break;
            case ThreadState::Ready: status = 0x02u; break;
            case ThreadState::Waiting:
            case ThreadState::Sleeping:
            case ThreadState::Delayed: status = 0x04u; break;
            case ThreadState::Created:
            case ThreadState::Completed: status = 0x10u; break;
            }
            rt.memory().zero(info + 4u, size - 4u);
            const std::uint32_t name_len = std::min<std::uint32_t>(static_cast<std::uint32_t>(t.name.size()), 31u);
            rt.memory().copy_in(info + 0x04u, std::span<const std::uint8_t>(
                reinterpret_cast<const std::uint8_t *>(t.name.data()), name_len));
            rt.memory().store32(info + 0x24u, t.attributes);
            rt.memory().store32(info + 0x28u, status);
            rt.memory().store32(info + 0x2Cu, t.entry);
            rt.memory().store32(info + 0x30u, t.stack_bottom);
            rt.memory().store32(info + 0x34u, t.stack_size);
            rt.memory().store32(info + 0x38u, ctx.gpr[28]);
            rt.memory().store32(info + 0x3Cu, t.priority);
            rt.memory().store32(info + 0x40u, t.priority);
            rt.memory().store32(info + 0x44u, 0u);
            rt.memory().store32(info + 0x48u, -1);
            rt.memory().store32(info + 0x4Cu, t.wakeup_count);
            rt.memory().store32(info + 0x50u, t.exit_status);
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0xEA748E31u, [](Runtime &, AllegrexContext &ctx) {
            // Hardware (note 57): (thid, attr) in a0/a1; attr bits are OR-ed,
            // never assigned, and never reschedule.
            std::int32_t uid = static_cast<std::int32_t>(ctx.gpr[4]);
            if (uid == 0) uid = g_threads.current_uid;
            auto it = g_threads.threads.find(uid);
            if (it != g_threads.threads.end()) it->second.attributes |= ctx.gpr[5];
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0x71BC9871u, [](Runtime &rt, AllegrexContext &ctx) {
            std::int32_t uid = static_cast<std::int32_t>(ctx.gpr[4]);
            if (uid == 0) uid = g_threads.current_uid;
            std::uint32_t priority = ctx.gpr[5];
            if (priority == 0u) priority = thread_priority(g_threads.current_uid);
            if (priority < 8u || priority > 119u) { ctx.set_gpr(2, 0x80020193u); return; }
            auto it = g_threads.threads.find(uid);
            if (it == g_threads.threads.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            if (it->second.state == ThreadState::Created || it->second.state == ThreadState::Completed) {
                ctx.set_gpr(2, 0x800201A2u);
                return;
            }
            const bool self_change = uid == g_threads.current_uid;
            it->second.priority = priority;
            if (!self_change) {
                // PPSSPP moves a changed ready thread to the BACK of its new
                // priority queue.
                for (auto &c : g_threads.continuations) {
                    if (c.uid == uid) {
                        c.ready_sequence = g_threads.next_ready_sequence++;
                        c.front = false;
                    }
                }
            }
            if (self_change) {
                const auto best = best_ready();
                // KernelChangeThreadPriority marks self READY at the BACK of the
                // new priority queue, then reschedules; any ready thread at an
                // equal or better priority runs first (round robin on equal).
                const bool switch_away = !g_interrupts_suspended &&
                    best != g_threads.continuations.end() &&
                    thread_priority(best->uid) <= priority;
                if (switch_away) {
                    if (std::getenv("GT_SCHED_LOG"))
                        log_line("[sched] priority-switch self=1 uid=" + std::to_string(uid) +
                                 " prio=" + std::to_string(priority) +
                                 " best=" + std::to_string(best->uid) +
                                 " bestprio=" + std::to_string(thread_priority(best->uid)) +
                                 " us=" + std::to_string(virtual_time_us()));
                    const std::int32_t caller = g_threads.current_uid;
                    AllegrexContext saved = ctx;
                    saved.set_gpr(2, 0u);
                    saved.pc = ctx.gpr[31];
                    enqueue_continuation(caller, saved);
                    (void)activate_next_thread(rt, ctx, "thread-priority");
                    return;
                }
                ctx.set_gpr(2, 0u);
                return;
            }
            ctx.set_gpr(2, 0u);
            // Changing another thread to a strictly better priority than the
            // caller preempts the caller (which goes to the FRONT of its queue).
            preempt_current_if_better(rt, ctx, "thread-priority");
        });
        reg("ThreadManForUser", 0x9944F31Fu, [](Runtime &rt, AllegrexContext &ctx) {
            // suspend target thread: mark sleeping if not current
            auto it = g_threads.threads.find(static_cast<std::int32_t>(ctx.gpr[4]));
            if (it != g_threads.threads.end() && it->second.state != ThreadState::Completed) {
                it->second.state = ThreadState::Sleeping;
                it->second.suspended = wait_context(ctx, 0u);
            }
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0x75156E8Fu, [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_threads.threads.find(static_cast<std::int32_t>(ctx.gpr[4]));
            if (it != g_threads.threads.end() && it->second.state == ThreadState::Sleeping)
                enqueue_continuation(it->first, it->second.suspended);
            ctx.set_gpr(2, 0u);
            preempt_current_if_better(rt, ctx, "resume-thread");
        });
        reg("ThreadManForUser", 0x349D6D6Cu, [](Runtime &rt, AllegrexContext &ctx) {
            if (current_thread_in_callback()) { ctx.set_gpr(2, 0x80020064u); return; }
            // PPSSPP/hardware (note 57): run ALL pending callbacks of the
            // current thread in creation order; return 1 if any ran.
            std::vector<std::int32_t> pending;
            for (const auto &[uid, cb] : g_callbacks.cbs) {
                if (cb.owner == g_threads.current_uid && cb.notify_count != 0u)
                    pending.push_back(uid);
            }
            std::sort(pending.begin(), pending.end());
            bool ran = false;
            for (const std::int32_t uid : pending) {
                auto it = g_callbacks.cbs.find(uid);
                if (it == g_callbacks.cbs.end() || it->second.notify_count == 0u) continue;
                Callback cb = it->second;
                const std::uint32_t count = cb.notify_count;
                const std::uint32_t notify_arg = cb.notify_arg;
                it->second.notify_count = 0u;
                AllegrexContext call = ctx;
                const std::int32_t cb_uid = g_threads.current_uid;
                ++g_callback_depth[cb_uid];
                const bool ok = run_guest_call(rt, call, cb.function, count, notify_arg, cb.arg);
                if (--g_callback_depth[cb_uid] == 0u) g_callback_depth.erase(cb_uid);
                if (ok && call.gpr[2] != 0u) g_callbacks.cbs.erase(uid);
                if (!ok) { ctx.set_gpr(2, 0u); return; }
                ran = true;
            }
            ctx.set_gpr(2, ran ? 1u : 0u);
        });
        // semaphores
        reg("ThreadManForUser", 0xD6DA4BA1u, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string name = ctx.gpr[4] != 0u ? rt.memory().read_c_string(ctx.gpr[4], 128u) : "sem";
            const std::int32_t init = static_cast<std::int32_t>(ctx.gpr[6]);
            const std::int32_t max = static_cast<std::int32_t>(ctx.gpr[7]);
            const std::int32_t uid = static_cast<std::int32_t>(alloc_kernel_uid());
            g_sems.sems.emplace(uid, Semaphore{name, init, max, {}});
            log_line("[sema] create uid=" + std::to_string(uid) + " name=" + name +
                     " init=" + std::to_string(init) + " max=" + std::to_string(max));
            ctx.set_gpr(2, static_cast<std::uint32_t>(uid));
        });
        reg("ThreadManForUser", 0x28B6489Cu, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, g_sems.sems.erase(static_cast<std::int32_t>(ctx.gpr[4])) == 1u ? 0u : 0x80020198u);
        });
        reg("ThreadManForUser", 0x3F53E640u, [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_sems.sems.find(static_cast<std::int32_t>(ctx.gpr[4]));
            if (it == g_sems.sems.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            const std::int32_t signal = static_cast<std::int32_t>(ctx.gpr[5]);
            // Hardware (note 57): signalling past max fails with 0x800201AE.
            if (it->second.count + signal > it->second.maximum) {
                ctx.set_gpr(2, 0x800201AEu);
                return;
            }
            static int dbg_sig = 0;
            if (dbg_sig++ < 40) log_line("[semadbg] signal uid=" + std::to_string(ctx.gpr[4]) + " name=" + it->second.name + " n=" + std::to_string(signal) + " count=" + std::to_string(it->second.count) + " thread=" + std::to_string(g_threads.current_uid));
            it->second.count += signal;
            auto &ws = it->second.waiters;
            for (auto w = ws.begin(); w != ws.end();) {
                if (it->second.count >= w->requested) {
                    it->second.count -= w->requested;
                    w->ctx.set_gpr(2, 0u);
                    enqueue_continuation(w->uid, w->ctx);
                    w = ws.erase(w);
                } else ++w;
            }
            ctx.set_gpr(2, 0u);
            preempt_current_if_better(rt, ctx, "sema-signal");
        });
        auto sem_wait_impl = [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_sems.sems.find(static_cast<std::int32_t>(ctx.gpr[4]));
            if (it == g_sems.sems.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            const std::int32_t signal = static_cast<std::int32_t>(ctx.gpr[5]);
            static int dbg_wait = 0;
            if (dbg_wait++ < 40) log_line("[semadbg] wait uid=" + std::to_string(ctx.gpr[4]) + " name=" + it->second.name + " n=" + std::to_string(signal) + " count=" + std::to_string(it->second.count) + " thread=" + std::to_string(g_threads.current_uid));
            if (it->second.count >= signal) {
                it->second.count -= signal;
                ctx.set_gpr(2, 0u);
                return;
            }
            it->second.waiters.push_back({g_threads.current_uid, wait_context(ctx, 0u), signal});
            if (auto cur = g_threads.threads.find(g_threads.current_uid); cur != g_threads.threads.end())
                cur->second.state = ThreadState::Waiting;
            (void)activate_next_thread(rt, ctx, "wait-sema");
        };
        reg("ThreadManForUser", 0x4E3A1105u, sem_wait_impl);
        reg("ThreadManForUser", 0x6D212BACu, sem_wait_impl);
        reg("ThreadManForUser", 0x58B1F937u, [](Runtime &, AllegrexContext &ctx) {
            auto it = g_sems.sems.find(static_cast<std::int32_t>(ctx.gpr[4]));
            const std::int32_t signal = static_cast<std::int32_t>(ctx.gpr[5]);
            if (it != g_sems.sems.end() && it->second.count >= signal) {
                it->second.count -= signal;
                ctx.set_gpr(2, 0u);
            } else ctx.set_gpr(2, 0x800201A8u);
        });
        // event flags
        reg("ThreadManForUser", 0x55C20A00u, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string name = ctx.gpr[4] != 0u ? rt.memory().read_c_string(ctx.gpr[4], 128u) : "flag";
            const std::int32_t uid = static_cast<std::int32_t>(alloc_kernel_uid());
            g_flags.flags.emplace(uid, EventFlag{name, ctx.gpr[5], ctx.gpr[6], {}});
            log_line("[flag] create uid=" + std::to_string(uid) + " name=" + name +
                     " init=" + hex32(ctx.gpr[6]));
            ctx.set_gpr(2, static_cast<std::uint32_t>(uid));
        });
        reg("ThreadManForUser", 0xEF9E4C70u, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, g_flags.flags.erase(static_cast<std::int32_t>(ctx.gpr[4])) == 1u ? 0u : 0x80020198u);
        });
        reg("ThreadManForUser", 0x1FB15A32u, [](Runtime &rt, AllegrexContext &ctx) {
            const auto uid = static_cast<std::int32_t>(ctx.gpr[4]);
            auto it = g_flags.flags.find(uid);
            if (it == g_flags.flags.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            it->second.pattern |= ctx.gpr[5];
            wake_flag_waiters(rt, uid);
            ctx.set_gpr(2, 0u);
            preempt_current_if_better(rt, ctx, "flag-set");
        });
        reg("ThreadManForUser", 0x402FCF22u, [](Runtime &rt, AllegrexContext &ctx) {
            const auto uid = static_cast<std::int32_t>(ctx.gpr[4]);
            auto it = g_flags.flags.find(uid);
            if (it == g_flags.flags.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            const std::uint32_t bits = ctx.gpr[5];
            const std::uint32_t mode = ctx.gpr[6];
            const std::uint32_t out = ctx.gpr[7];
            if (flag_matches(it->second, bits, mode)) {
                std::uint32_t result = it->second.pattern;
                // Hardware (note 57): PSP_EVENT_WAITCLEAR is 0x20.
                if ((mode & 0x20u) != 0u) it->second.pattern &= ~bits;
                if (out != 0u && rt.memory().contains(out, 4u)) rt.memory().store32(out, result);
                ctx.set_gpr(2, 0u);
                return;
            }
            it->second.waiters.push_back({g_threads.current_uid, wait_context(ctx, 0u), bits, mode, out});
            if (auto cur = g_threads.threads.find(g_threads.current_uid); cur != g_threads.threads.end())
                cur->second.state = ThreadState::Waiting;
            (void)activate_next_thread(rt, ctx, "wait-flag");
        });
        reg("ThreadManForUser", 0x328C546Au, [](Runtime &, AllegrexContext &ctx) {
            const auto uid = static_cast<std::int32_t>(ctx.gpr[4]);
            auto it = g_flags.flags.find(uid);
            if (it == g_flags.flags.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            ctx.set_gpr(2, flag_matches(it->second, ctx.gpr[5], ctx.gpr[6]) ? 0u : 0x800201A8u);
        });
        reg("ThreadManForUser", 0x30FD48F0u, [](Runtime &, AllegrexContext &ctx) {
            auto it = g_flags.flags.find(static_cast<std::int32_t>(ctx.gpr[4]));
            if (it != g_flags.flags.end()) it->second.pattern &= ~ctx.gpr[5];
            ctx.set_gpr(2, 0u);
        });
        // callbacks
        reg("ThreadManForUser", 0xE81CAF8Fu, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string name = ctx.gpr[4] != 0u ? rt.memory().read_c_string(ctx.gpr[4], 128u) : "cb";
            const std::int32_t uid = static_cast<std::int32_t>(alloc_kernel_uid());
            g_callbacks.cbs.emplace(uid, Callback{name, ctx.gpr[5], ctx.gpr[6], 0, 0, g_threads.current_uid});
            ctx.set_gpr(2, static_cast<std::uint32_t>(uid));
        });
        reg("ThreadManForUser", 0xEDBA5844u, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, g_callbacks.cbs.erase(static_cast<std::int32_t>(ctx.gpr[4])) == 1u ? 0u : 0x80020198u);
        });
        reg("ThreadManForUser", 0x19CFF145u, [](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t workarea = ctx.gpr[4];
            if (!rt.memory().contains(workarea, 40u))  { ctx.set_gpr(2, 0x80020198u); return; }
            LwMutexState m{};
            m.workarea = workarea;
            m.attr = ctx.gpr[6];
            m.lock_level = static_cast<std::int32_t>(ctx.gpr[7]);
            m.lock_thread = m.lock_level > 0 ? g_threads.current_uid : 0;
            m.uid = alloc_kernel_uid();
            write_lw_workarea(rt, m);
            log_line("[lwmutex] create workarea=" + hex32(workarea) + " uid=" + std::to_string(m.uid) +
                     " attr=" + hex32(m.attr) + " initial=" + std::to_string(m.lock_level));
            g_lwmux.muxes.emplace(workarea, std::move(m));
            ctx.set_gpr(2, 0u);
        });
        reg("ThreadManForUser", 0x60107536u, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, g_lwmux.muxes.erase(ctx.gpr[4]) == 1u ? 0u : 0x80020198u);
        });
        reg("Kernel_Library", 0xBEA46419u, [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_lwmux.muxes.find(ctx.gpr[4]);
            if (it == g_lwmux.muxes.end()) {
                log_line("[lwmutex] lock-unknown workarea=" + hex32(ctx.gpr[4]));
                ctx.set_gpr(2, 0x80020198u);
                return;
            }
            const std::uint32_t count = ctx.gpr[5] != 0u ? ctx.gpr[5] : 1u;
            // Hardware (note 57): attr 0x200 recursive, else double lock by
            // the owner fails with 0x800201CF.
            if (it->second.lock_level > 0 && it->second.lock_thread == g_threads.current_uid &&
                (it->second.attr & 0x200u) == 0u) {
                ctx.set_gpr(2, 0x800201CFu);
                return;
            }
            if (lw_try_acquire(rt, it->second, count)) { ctx.set_gpr(2, 0u); return; }
            const std::uint32_t timeout = ctx.gpr[6];
            it->second.waiters.push_back({g_threads.current_uid, count, timeout, wait_context(ctx, 0u)});
            write_lw_workarea(rt, it->second);
            if (auto cur = g_threads.threads.find(g_threads.current_uid); cur != g_threads.threads.end())
                cur->second.state = ThreadState::Waiting;
            (void)activate_next_thread(rt, ctx, "lock-lwmutex");
        });
        reg("Kernel_Library", 0x1FC64E09u, [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_lwmux.muxes.find(ctx.gpr[4]);
            if (it == g_lwmux.muxes.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            const std::uint32_t count = ctx.gpr[5] != 0u ? ctx.gpr[5] : 1u;
            if (it->second.lock_level > 0 && it->second.lock_thread == g_threads.current_uid &&
                (it->second.attr & 0x200u) == 0u) {
                ctx.set_gpr(2, 0x800201CFu);
                return;
            }
            if (lw_try_acquire(rt, it->second, count)) { ctx.set_gpr(2, 0u); return; }
            const std::uint32_t timeout = ctx.gpr[6];
            it->second.waiters.push_back({g_threads.current_uid, count, timeout, wait_context(ctx, 0u)});
            write_lw_workarea(rt, it->second);
            if (auto cur = g_threads.threads.find(g_threads.current_uid); cur != g_threads.threads.end())
                cur->second.state = ThreadState::Waiting;
            (void)activate_next_thread(rt, ctx, "lock-lwmutex-cb");
        });
        reg("Kernel_Library", 0xDC692EE3u, [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_lwmux.muxes.find(ctx.gpr[4]);
            if (it == g_lwmux.muxes.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            const std::uint32_t count = ctx.gpr[5] != 0u ? ctx.gpr[5] : 1u;
            ctx.set_gpr(2, lw_try_acquire(rt, it->second, count) ? 0u : 0x800201A8u);
        });
        reg("Kernel_Library", 0x15B6446Bu, [](Runtime &rt, AllegrexContext &ctx) {
            auto it = g_lwmux.muxes.find(ctx.gpr[4]);
            if (it == g_lwmux.muxes.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            LwMutexState &m = it->second;
            if (m.lock_level <= 0 || m.lock_thread != g_threads.current_uid) { ctx.set_gpr(2, 0x800201CCu); return; }
            const std::int32_t count = static_cast<std::int32_t>(ctx.gpr[5] != 0u ? ctx.gpr[5] : 1u);
            m.lock_level -= count;
            if (m.lock_level <= 0) {
                m.lock_level = 0;
                m.lock_thread = 0;
            }
            write_lw_workarea(rt, m);
            lw_wake_waiter(rt, m);
            ctx.set_gpr(2, 0u);
            preempt_current_if_better(rt, ctx, "lwmutex-unlock");
        });
        reg("ThreadManForUser", 0xB7D098C6u, [](Runtime &rt, AllegrexContext &ctx) {
            const std::string name = ctx.gpr[4] != 0u ? rt.memory().read_c_string(ctx.gpr[4], 128u) : "mutex";
            const std::uint32_t attr = ctx.gpr[5];
            const std::int32_t count = static_cast<std::int32_t>(ctx.gpr[6]);
            const std::int32_t uid = static_cast<std::int32_t>(alloc_kernel_uid());
            PlainMutex m{};
            m.name = name;
            m.attr = attr;
            m.count = count;
            m.owner = count > 0 ? g_threads.current_uid : -1;
            g_mutexes.entries.emplace(uid, std::move(m));
            log_line("[mutex] create uid=" + std::to_string(uid) + " name=" + name +
                     " attr=" + hex32(attr) + " count=" + std::to_string(count));
            ctx.set_gpr(2, static_cast<std::uint32_t>(uid));
        });
        reg("ThreadManForUser", 0xB011B11Fu, [](Runtime &rt, AllegrexContext &ctx) {
            const std::int32_t uid = static_cast<std::int32_t>(ctx.gpr[4]);
            auto it = g_mutexes.entries.find(uid);
            if (it == g_mutexes.entries.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            PlainMutex &m = it->second;
            const std::uint32_t requested = ctx.gpr[5] != 0u ? ctx.gpr[5] : 1u;
            if (m.count == 0) {
                m.owner = g_threads.current_uid;
                m.count = static_cast<std::int32_t>(requested);
                ctx.set_gpr(2, 0u);
                return;
            }
            if (m.owner == g_threads.current_uid) {
                // Hardware (note 57): attr 0x200 recursive, else 0x800201C8.
                if ((m.attr & 0x200u) == 0u) { ctx.set_gpr(2, 0x800201C8u); return; }
                m.count += static_cast<std::int32_t>(requested);
                ctx.set_gpr(2, 0u);
                return;
            }
            m.waiters.push_back({g_threads.current_uid, requested, ctx.gpr[6], wait_context(ctx, 0u)});
            if (auto cur = g_threads.threads.find(g_threads.current_uid); cur != g_threads.threads.end())
                cur->second.state = ThreadState::Waiting;
            (void)activate_next_thread(rt, ctx, "lock-mutex");
        });
        reg("ThreadManForUser", 0x6B30100Fu, [](Runtime &rt, AllegrexContext &ctx) {
            const std::int32_t uid = static_cast<std::int32_t>(ctx.gpr[4]);
            auto it = g_mutexes.entries.find(uid);
            if (it == g_mutexes.entries.end()) { ctx.set_gpr(2, 0x80020198u); return; }
            PlainMutex &m = it->second;
            const std::int32_t count = static_cast<std::int32_t>(ctx.gpr[5] != 0u ? ctx.gpr[5] : 1u);
            if (m.owner != g_threads.current_uid || m.count < count) { ctx.set_gpr(2, 0x800201C5u); return; }
            m.count -= count;
            if (m.count <= 0) {
                m.count = 0;
                m.owner = -1;
                if (!m.waiters.empty()) {
                    const LwMutexWaiter w = m.waiters.front();
                    m.waiters.erase(m.waiters.begin());
                    m.owner = w.uid;
                    m.count = static_cast<std::int32_t>(w.lock_count);
                    AllegrexContext resumed = w.ctx;
                    resumed.set_gpr(2, 0u);
                    enqueue_continuation(w.uid, resumed);
                }
            }
            ctx.set_gpr(2, 0u);
            preempt_current_if_better(rt, ctx, "mutex-unlock");
        });
        reg("ThreadManForUser", 0xF8170FBEu, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, g_mutexes.entries.erase(static_cast<std::int32_t>(ctx.gpr[4])) == 1u ? 0u : 0x80020198u);
        });
        reg("ThreadManForUser", 0xC07BB470u, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, alloc_kernel_uid());
        });
        reg("ThreadManForUser", 0x6652B8CAu, [](Runtime &, AllegrexContext &ctx) {
            const std::uint64_t interval_us = ctx.gpr[4];
            const std::uint32_t handler = ctx.gpr[5];
            if (interval_us == 0u || handler == 0u) { ctx.set_gpr(2, 0x800200D3u); return; }
            const std::uint32_t uid = alloc_kernel_uid();
            AlarmEntry alarm{};
            alarm.uid = uid;
            alarm.handler = handler;
            alarm.common = ctx.gpr[6];
            alarm.interval_ns = interval_us * 1000ull;
            alarm.next_ns = g_virtual_time_ns + alarm.interval_ns;
            g_alarms.emplace(uid, alarm);
            log_line("[alarm] set uid=" + std::to_string(uid) + " interval_us=" +
                     std::to_string(interval_us) + " handler=" + hex32(handler));
            ctx.set_gpr(2, uid);
        });
        for (auto nid : {0xED1410E0u, 0x623AE665u}) {
            reg("ThreadManForUser", nid, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        }
        reg("ThreadManForUser", 0x7E65B999u, [](Runtime &, AllegrexContext &ctx) {
            g_alarms.erase(static_cast<std::uint32_t>(ctx.gpr[4]));
            ctx.set_gpr(2, 0u);
        });

}
}
