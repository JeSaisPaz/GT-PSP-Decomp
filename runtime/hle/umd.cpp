#include "hle/hle.hpp"
namespace gt::hle {
namespace {
std::int32_t g_umd_callback_id = 0;
inline void notify_umd_callback(std::uint32_t arg) {
    if (g_umd_callback_id == 0) return;
    auto it = gt::core::g_callbacks.cbs.find(g_umd_callback_id);
    if (it == gt::core::g_callbacks.cbs.end()) return;
    ++it->second.notify_count;
    it->second.notify_arg = arg;
}
}
void register_umd(psprecomp::Runtime &rt) {
    using namespace gt::core;
    auto reg = [&rt](std::string lib, std::uint32_t nid,
                     std::function<void(psprecomp::Runtime &, psprecomp::AllegrexContext &)> fn) {
        gt::core::hle_register(rt, std::move(lib), nid, std::move(fn));
    };
        // ---------- HLE: UMD ----------
        reg("sceUmdUser", 0x46EBB729u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 1u); });
        reg("sceUmdUser", 0xC6183D47u, [](Runtime &rt, AllegrexContext &ctx) {
            // sceUmdActivate(mode, name): notify the registered drive callback
            // with PRESENT | READABLE | READY (SDK-version bit set in PPSSPP).
            const std::uint32_t mode = ctx.gpr[4];
            const std::uint32_t name = ctx.gpr[5];
            if (mode < 1u || mode > 2u) { ctx.set_gpr(2, 0x80010016u); return; }
            std::string path;
            if (name != 0u && rt.memory().contains(name, 1u)) path = rt.memory().read_c_string(name, 32u);
            if (path.rfind("disc0:", 0) != 0) { ctx.set_gpr(2, 0x80010016u); return; }
            notify_umd_callback(0x02u | 0x20u | 0x10u);
            ctx.set_gpr(2, 0u);
        });
        reg("sceUmdUser", 0xAEE7404Du, [](Runtime &, AllegrexContext &ctx) {
            const std::int32_t cbid = static_cast<std::int32_t>(ctx.gpr[4]);
            if (g_callbacks.cbs.find(cbid) == g_callbacks.cbs.end()) { ctx.set_gpr(2, 0x80010016u); return; }
            g_umd_callback_id = cbid;
            ctx.set_gpr(2, 0u);
        });
        reg("sceUmdUser", 0xBD2BDE07u, [](Runtime &, AllegrexContext &ctx) {
            const std::int32_t cbid = static_cast<std::int32_t>(ctx.gpr[4]);
            if (cbid != g_umd_callback_id) { ctx.set_gpr(2, 0x80010016u); return; }
            g_umd_callback_id = 0;
            ctx.set_gpr(2, 0u);
        });
        reg("sceUmdUser", 0x6B4A146Cu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0x32u); });
        reg("sceUmdUser", 0x8EF08FCEu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("sceUmdUser", 0x340B7686u, [](Runtime &rt, AllegrexContext &ctx) {
            if (ctx.gpr[4] != 0u && rt.memory().contains(ctx.gpr[4], 8u)) {
                rt.memory().zero(ctx.gpr[4], 8u);
                rt.memory().store32(ctx.gpr[4] + 4u, 0x10u); // media type 0x10 = game UMD
            }
            ctx.set_gpr(2, 0u);
        });
        reg("sceUmdUser", 0x6AF9B50Au, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });


}
}
