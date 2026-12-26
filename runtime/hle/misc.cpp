#include "hle/hle.hpp"
namespace gt::hle {
void register_misc(psprecomp::Runtime &rt) {
    using namespace gt::core;
    auto reg = [&rt](std::string lib, std::uint32_t nid,
                     std::function<void(psprecomp::Runtime &, psprecomp::AllegrexContext &)> fn) {
        gt::core::hle_register(rt, std::move(lib), nid, std::move(fn));
    };
        reg("LoadExecForUser", 0x05572A5Fu, [](Runtime &rt, AllegrexContext &ctx) {
            log_line("[loadexec] ExitGame requested");
            rt.stop("sceKernelExitGame requested");
            ctx.set_gpr(2, 0u);
        });
        reg("LoadExecForUser", 0x4AC57943u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        // sceNetInit: PPSSPP v2.0 (Librarian answer 20261216T190500Z) reserves
        // two fixed 4 KiB stacks from the top of user memory and the pool low.
        reg("sceNet", 0x39AF39A6u, [](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t pool_size = ctx.gpr[4];
            if (pool_size == 0u) { ctx.set_gpr(2, 0x800200D3u); return; }
            if (g_net_inited) {
                for (const auto &b : g_net_blocks) {
                    if (b.first != 0u) user_mem_add_free(b.first, b.first + b.second);
                }
            }
            g_net_blocks.clear();
            g_net_blocks.emplace_back(user_mem_alloc(0x1000u, true, 16u, 16u), 0x1000u);
            g_net_blocks.emplace_back(user_mem_alloc(0x1000u, true, 16u, 16u), 0x1000u);
            g_net_blocks.emplace_back(user_mem_alloc(pool_size, false, 16u, 16u), pool_size);
            g_net_inited = true;
            ctx.set_gpr(2, 0u);
        });
        reg("sceNet", 0x281928A9u, [](Runtime &, AllegrexContext &ctx) {
            if (g_net_inited) {
                for (const auto &b : g_net_blocks) {
                    if (b.first != 0u) user_mem_add_free(b.first, b.first + b.second);
                }
                g_net_blocks.clear();
                g_net_inited = false;
            }
            ctx.set_gpr(2, 0u);
        });
        reg("ModuleMgrForUser", 0x977DE386u, [](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t path = ctx.gpr[4];
            const std::string name = path != 0u ? rt.memory().read_c_string(path, 256u) : std::string();
            const std::uint32_t uid = alloc_kernel_uid();
            (void)gt::hle::psmf_load_module(rt, name);
            log_line("[module] load \"" + name + "\" uid=" + std::to_string(uid));
            ctx.set_gpr(2, uid);
        });
        reg("ModuleMgrForUser", 0x50F0C1ECu, [](Runtime &, AllegrexContext &ctx) {
            // PPSSPP/PSP: returns the module UID on success.
            ctx.set_gpr(2, ctx.gpr[4]);
        });
        reg("ModuleMgrForUser", 0xD1FF982Au, [](Runtime &, AllegrexContext &ctx) {
            // PPSSPP: StopModule returns 0.
            ctx.set_gpr(2, 0u);
        });
        reg("ModuleMgrForUser", 0x2E0911AAu, [](Runtime &, AllegrexContext &ctx) {
            // PPSSPP: UnloadModule returns the module UID.
            ctx.set_gpr(2, ctx.gpr[4]);
        });
        reg("ModuleMgrForUser", 0xF0A26395u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, g_module_uid); });
        reg("ModuleMgrForUser", 0xD8B73127u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, g_module_uid); });
        reg("ModuleMgrForUser", 0x644395E2u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("ModuleMgrForUser", 0x748CBED9u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("ModuleMgrForUser", 0x8F2DF740u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });

        for (auto nid : {0x79D1C3FAu, 0xB435DEC5u, 0xBFA98062u, 0x34B9FA9Eu, 0x3EE30821u}) {
            reg("UtilsForUser", nid, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        }
        // sceWlanGetEtherAddr: a fixed address; without it the game used what its stack held (it seeds the used-car shop).
        reg("sceWlanDrv", 0x0C622081u, [](Runtime &rt, AllegrexContext &ctx) {
            constexpr std::uint8_t mac[6] = {0x02u, 0x47u, 0x54u, 0x50u, 0x53u, 0x50u};
            for (std::uint32_t i = 0u; i < 6u; ++i) rt.memory().store8(ctx.gpr[4] + i, mac[i]);
            ctx.set_gpr(2, 0u);
        });
        reg("sceImpose", 0x36AA6E91u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceSuspendForUser", 0x090CCB3Fu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });


}
}
