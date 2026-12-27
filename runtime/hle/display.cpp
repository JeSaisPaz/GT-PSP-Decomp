#include "hle/hle.hpp"
namespace gt::hle {
void register_display(psprecomp::Runtime &rt) {
    using namespace gt::core;
    auto reg = [&rt](std::string lib, std::uint32_t nid,
                     std::function<void(psprecomp::Runtime &, psprecomp::AllegrexContext &)> fn) {
        gt::core::hle_register(rt, std::move(lib), nid, std::move(fn));
    };
        // ---------- HLE: display ----------
        reg("sceDisplay", 0x0E20F177u, [](Runtime &rt, AllegrexContext &ctx) {
            log_line("[display] SetMode mode=" + hex32(ctx.gpr[4]) + " width=" + std::to_string(ctx.gpr[5]) +
                     " height=" + std::to_string(ctx.gpr[6]));
            g_display_width = ctx.gpr[5];
            g_display_height = ctx.gpr[6];
            ctx.set_gpr(2, 0u);
            // PPSSPP/hardware: SetMode implicitly waits for the next vblank start.
            wait_for_next_vblank(rt, ctx);
        });
        reg("sceDisplay", 0x289D82FEu, [](Runtime &, AllegrexContext &ctx) {
            const std::uint32_t top = ctx.gpr[4];
            const std::uint32_t width = ctx.gpr[5];
            log_line("[display] SetFrameBuf top=" + hex32(top) + " width=" + std::to_string(width) +
                     " sync=" + std::to_string(ctx.gpr[6]));
            g_display_fb_top = top;
            g_display_fb_stride = width;
            g_display_fb_valid = top != 0u && width != 0u;
            if (g_frame_done_hook && g_display_fb_valid) g_frame_done_hook(top, width);
            if (g_display_target_hook) g_display_target_hook(g_display_fb_valid ? top : 0u);
            ctx.set_gpr(2, 0u);
        });
        auto vblank_wait = [](Runtime &rt, AllegrexContext &ctx) {
            if (g_vblank_count <= 10u)
                log_line("[display] WaitVblank #" + std::to_string(g_vblank_count) + " thread=" +
                         std::to_string(g_threads.current_uid));
            ctx.set_gpr(2, 0u);
            wait_for_next_vblank(rt, ctx);
        };
        reg("sceDisplay", 0x36CDFADEu, [](Runtime &rt, AllegrexContext &ctx) {
            // Hardware (note 57): WaitVblank within the first ~715 us after a
            // vblank start returns 1 immediately; later it waits to the next
            // start and returns 0. WaitVblankStart always waits and returns 0.
            const std::uint64_t last_ns = g_vblank_count * kDisplayVblankPeriodNs;
            if (g_vblank_count > 0u && g_virtual_time_ns >= last_ns &&
                g_virtual_time_ns - last_ns <= 715000ull) {
                ctx.set_gpr(2, 1u);
                return;
            }
            ctx.set_gpr(2, 0u);
            wait_for_next_vblank(rt, ctx);
        });
        reg("sceDisplay", 0x46F186C3u, vblank_wait);
}
}
