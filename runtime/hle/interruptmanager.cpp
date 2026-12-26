#include "hle/hle.hpp"
namespace gt::hle {
void register_interruptmanager(psprecomp::Runtime &rt) {
    using namespace gt::core;
    auto reg = [&rt](std::string lib, std::uint32_t nid,
                     std::function<void(psprecomp::Runtime &, psprecomp::AllegrexContext &)> fn) {
        gt::core::hle_register(rt, std::move(lib), nid, std::move(fn));
    };
        // ---------- HLE: InterruptManager ----------
        reg("InterruptManager", 0xCA04A2B9u, [](Runtime &, AllegrexContext &ctx) {
            const std::uint32_t key = (ctx.gpr[4] << 8u) | (ctx.gpr[5] & 0xFFu);
            g_subintrs[key] = SubIntr{ctx.gpr[6], ctx.gpr[7], g_subintrs.count(key) ? g_subintrs[key].enabled : false};
            log_line("[intr] register int=" + std::to_string(ctx.gpr[4]) + " sub=" + std::to_string(ctx.gpr[5]) +
                     " handler=" + hex32(ctx.gpr[6]) + " arg=" + hex32(ctx.gpr[7]));
            if (ctx.gpr[4] == 30u) g_vblank_interrupt_armed = true;
            ctx.set_gpr(2, 0u);
        });
        reg("InterruptManager", 0xD61E6961u, [](Runtime &, AllegrexContext &ctx) {
            g_subintrs.erase((ctx.gpr[4] << 8u) | (ctx.gpr[5] & 0xFFu));
            ctx.set_gpr(2, 0u);
        });
        reg("InterruptManager", 0xFB8E22ECu, [](Runtime &, AllegrexContext &ctx) {
            const std::uint32_t key = (ctx.gpr[4] << 8u) | (ctx.gpr[5] & 0xFFu);
            if (auto it = g_subintrs.find(key); it != g_subintrs.end()) it->second.enabled = true;
            log_line("[intr] enable int=" + std::to_string(ctx.gpr[4]) + " sub=" + std::to_string(ctx.gpr[5]));
            ctx.set_gpr(2, 0u);
        });


}
}
