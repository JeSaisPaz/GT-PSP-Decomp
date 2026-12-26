#include "hle/hle.hpp"
namespace gt::hle {
void register_utility(psprecomp::Runtime &rt) {
    using namespace gt::core;
    auto reg = [&rt](std::string lib, std::uint32_t nid,
                     std::function<void(psprecomp::Runtime &, psprecomp::AllegrexContext &)> fn) {
        gt::core::hle_register(rt, std::move(lib), nid, std::move(fn));
    };
        // ---------- HLE: utility/power/rtc/ctrl/misc ----------
        // PPSSPP v2.0 sceUtilityLoadModule table (Librarian answers 20261217T120000Z
        // / 20261217T123000Z). Block sizes are PPSSPP estimates (EX-13).
        struct UtilityModuleDef {
            std::uint32_t id;
            std::uint32_t size;
            std::uint32_t dep;
        };
        static constexpr UtilityModuleDef kUtilityModules[] = {
            {0x100u, 0x14000u, 0u}, {0x101u, 0x20000u, 0u}, {0x102u, 0x58000u, 0u},
            {0x300u, 0u, 0u},       {0x301u, 0u, 0u},
            {0x302u, 0x8000u, 0x300u}, {0x303u, 0xC000u, 0x300u},
            {0x304u, 0x4000u, 0u},  {0x308u, 0x3C000u, 0x300u},
            {0x3FFu, 0u, 0u},       {0x500u, 0u, 0u},
        };
        auto find_utility_module = [](std::uint32_t id) -> const UtilityModuleDef * {
            for (const auto &m : kUtilityModules)
                if (m.id == id) return &m;
            return nullptr;
        };
        auto utility_result = [](Runtime &rt, AllegrexContext &ctx, std::uint32_t ret,
                                 std::uint32_t delay_us) {
            ctx.set_gpr(2, ret);
            (void)delay_current_thread(rt, ctx, delay_us, ret);
        };
        reg("sceUtility", 0x2A2B3DE0u, [=](Runtime &rt, AllegrexContext &ctx) {
            // sceUtilityLoadModule(id): errors are delayed like successes too.
            const std::uint32_t id = ctx.gpr[4];
            const auto *mod = find_utility_module(id);
            const std::uint32_t delay_us = id == 0x3FFu ? 130u : 25000u;
            if (mod == nullptr) { utility_result(rt, ctx, 0x80111101u, delay_us); return; }
            if (g_utility_module_blocks.count(id) != 0u) {
                utility_result(rt, ctx, 0x80111102u, delay_us);
                return;
            }
            if (mod->dep != 0u && g_utility_module_blocks.count(mod->dep) == 0u) {
                utility_result(rt, ctx, 0x8002013Cu, delay_us);
                return;
            }
            std::uint32_t addr = 0u;
            if (mod->size != 0u) addr = user_mem_alloc(mod->size, false, 16u, 16u);
            g_utility_module_blocks[id] = addr;
            log_line("[utility] LoadModule id=" + std::to_string(id) + " block=" + hex32(addr));
            utility_result(rt, ctx, 0u, delay_us);
        });
        reg("sceUtility", 0xE49BFE92u, [=](Runtime &rt, AllegrexContext &ctx) {
            // sceUtilityUnloadModule(id): frees the block; no dependency check.
            const std::uint32_t id = ctx.gpr[4];
            const auto *mod = find_utility_module(id);
            const std::uint32_t delay_us = id == 0x3FFu ? 110u : 400u;
            if (mod == nullptr) { utility_result(rt, ctx, 0x80111101u, delay_us); return; }
            const auto it = g_utility_module_blocks.find(id);
            if (it == g_utility_module_blocks.end()) {
                utility_result(rt, ctx, 0x80111103u, delay_us);
                return;
            }
            if (it->second != 0u)
                user_mem_add_free(it->second, it->second + align_up_pow2(mod->size, 16u));
            g_utility_module_blocks.erase(it);
            utility_result(rt, ctx, 0u, delay_us);
        });
        reg("sceUtility", 0x34B78343u, [](Runtime &rt, AllegrexContext &ctx) {
            // GetSystemParamString(id, buf, size)
            const std::uint32_t buf = ctx.gpr[5], size = ctx.gpr[6];
            if (buf != 0u && rt.memory().contains(buf, size)) rt.memory().zero(buf, size);
            ctx.set_gpr(2, 0u);
        });
        reg("sceUtility", 0xA5DA2406u, [](Runtime &rt, AllegrexContext &ctx) {
            // sceUtilityGetSystemParamInt(id, destAddr): write PPSSPP defaults.
            const std::uint32_t id = ctx.gpr[4];
            const std::uint32_t dest = ctx.gpr[5];
            std::uint32_t param = 0u;
            switch (id) {
            case 2: param = 0u; break;   // adhoc channel AUTO
            case 3: param = 0u; break;   // WLAN powersave off
            case 4: param = 1u; break;   // date format MMDDYYYY
            case 5: param = 0u; break;   // time format 24hr
            case 6: param = 0u; break;   // timezone
            case 7: param = 0u; break;   // daylight savings std
            case 8: param = g_psp_language; break;
            case 9: param = 1u; break;   // button preference CROSS
            case 10: param = 0u; break;  // parental lock
            default:
                ctx.set_gpr(2, 0x8002012Du); // INVALID_SYSTEM_PARAM_ID
                return;
            }
            if (dest != 0u && rt.memory().contains(dest, 4u)) rt.memory().store32(dest, param);
            ctx.set_gpr(2, 0u);
        });
        reg("scePower", 0x04B7766Eu, [](Runtime &, AllegrexContext &ctx) {
            // PPSSPP v2.0 (Librarian answer 20261216T192500Z): registering a
            // power callback notifies it immediately with 0x10E4.
            const std::int32_t cbid = static_cast<std::int32_t>(ctx.gpr[5]);
            if (auto it = g_callbacks.cbs.find(cbid); it != g_callbacks.cbs.end()) {
                ++it->second.notify_count;
                it->second.notify_arg = 0x10E4u;
            }
            ctx.set_gpr(2, 0u);
        });
        reg("scePower", 0xDFA8BAF8u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        static std::uint32_t g_cpu_clock_mhz = 222u;
        reg("scePower", 0xFDB5BFE9u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, g_cpu_clock_mhz); });
        reg("scePower", 0xEBD177D6u, [](Runtime &rt, AllegrexContext &ctx) {
            // scePowerSetClockFrequency(pll, cpu, bus): PPSSPP/hardware ~150 ms.
            g_cpu_clock_mhz = ctx.gpr[5] != 0u ? ctx.gpr[5] : ctx.gpr[4];
            if (!delay_current_thread(rt, ctx, 150000u, 0u)) return;
            ctx.set_gpr(2, 0u);
        });


}
}
