#include "hle/hle.hpp"
#include "mod/menu_mouse.hpp"
namespace gt::hle {
void register_ctrl(psprecomp::Runtime &rt) {
    using namespace gt::core;
    auto reg = [&rt](std::string lib, std::uint32_t nid,
                     std::function<void(psprecomp::Runtime &, psprecomp::AllegrexContext &)> fn) {
        gt::core::hle_register(rt, std::move(lib), nid, std::move(fn));
    };
        static int ctrl_mode = 0;
        reg("sceCtrl", 0x1F4011E6u, [](Runtime &, AllegrexContext &ctx) {
            ctrl_mode = static_cast<int>(ctx.gpr[4]);
            ctx.set_gpr(2, 0u);
        });
        reg("sceCtrl", 0x6A2774F3u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceCtrl", 0x1F803938u, [](Runtime &rt, AllegrexContext &ctx) {
            static std::uint64_t next_sample_us = 0u;
            const std::uint32_t pad = ctx.gpr[4], count = ctx.gpr[5];
            if (pad != 0u && rt.memory().contains(pad, count * 16u)) {
                rt.memory().zero(pad, count * 16u);
                const std::uint64_t now = virtual_time_us();
                std::uint32_t buttons = g_ctrl_buttons;
                std::uint8_t lx = g_ctrl_lx, ly = g_ctrl_ly;
                g_pad_accel = g_ctrl_accel;
                g_pad_brake = g_ctrl_brake;
                apply_scripted_input(now, buttons, lx, ly, g_pad_accel, g_pad_brake);
                static std::uint32_t before = 0u;
                gt::pc::g_ctrl_pressed |= buttons & ~before;
                before = buttons;
                for (std::uint32_t i = 0; i < count; ++i) {
                    // SceCtrlData: TimeStamp(0), Buttons(4), Lx(8), Ly(9), ...
                    rt.memory().store32(pad + i * 16u + 0u, static_cast<std::uint32_t>(now));
                    rt.memory().store32(pad + i * 16u + 4u, buttons);
                    if (ctrl_mode == 1) {
                        rt.memory().store8(pad + i * 16u + 8u, lx);
                        rt.memory().store8(pad + i * 16u + 9u, ly);
                    }
                }
            }
            const std::uint64_t now = virtual_time_us();
            if (next_sample_us != 0u && now < next_sample_us) {
                (void)delay_current_thread(rt, ctx, static_cast<std::uint32_t>(next_sample_us - now));
                return;
            }
            next_sample_us = now + 16683u;
            ctx.set_gpr(2, 0u);
        });
}
}
