#include "hle/hle.hpp"
namespace gt::hle {
void register_kernel_library(psprecomp::Runtime &rt) {
    using namespace gt::core;
    auto reg = [&rt](std::string lib, std::uint32_t nid,
                     std::function<void(psprecomp::Runtime &, psprecomp::AllegrexContext &)> fn) {
        gt::core::hle_register(rt, std::move(lib), nid, std::move(fn));
    };
        // Kernel_Library interrupt suspend/resume: return previous enable state.
        reg("Kernel_Library", 0x092968F4u, [](Runtime &, AllegrexContext &ctx) {
            const std::uint32_t previous = g_interrupts_suspended ? 0u : 1u;
            g_interrupts_suspended = true;
            ctx.set_gpr(2, previous);
        });
        reg("Kernel_Library", 0x5F10D406u, [](Runtime &rt, AllegrexContext &ctx) {
            const bool enable = (ctx.gpr[4] & 1u) != 0u;
            g_interrupts_suspended = !enable;
            ctx.set_gpr(2, 0u);
            // PPSSPP CpuResumeIntr(1): enable interrupts and reschedule.
            if (enable) preempt_current_if_better(rt, ctx, "intr-resume");
        });



}
}
