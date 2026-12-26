#include "hle/hle.hpp"
namespace gt::hle {
namespace {
void drain_ge_callbacks(Runtime &rt, AllegrexContext &ctx) {
    gt::core::schedule_ge_callbacks(rt, ctx);
}
void notify_first_ge(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t list,
                     std::uint32_t stall, std::uint32_t cbid, std::uint32_t arg) {
    if (gt::core::g_first_ge_seen) return;
    gt::core::g_first_ge_seen = true;
    gt::core::log_line("[ge] FIRST sceGeListEnQueue list=" + gt::core::hex32(list) +
                       " stall=" + gt::core::hex32(stall) + " cbid=" + gt::core::hex32(cbid) +
                       " arg=" + gt::core::hex32(arg) + " ra=" + gt::core::hex32(ctx.gpr[31]) +
                       " thread=" + std::to_string(gt::core::g_threads.current_uid) +
                       " virtual_us=" + std::to_string(gt::core::virtual_time_us()));
    if (rt.memory().contains(list, 884u)) {
        std::ofstream out(gt::core::g_dump_dir + "/first_ge.bin", std::ios::binary | std::ios::trunc);
        out.write(reinterpret_cast<const char *>(rt.memory().raw_pointer(list, 884u)), 884);
        gt::core::log_line("[ge] dumped 884 bytes of list to " + gt::core::g_dump_dir + "/first_ge.bin");
    } else {
        gt::core::log_line("[ge] list address not in mapped memory for dump");
    }
}
} // namespace
void register_ge_user(psprecomp::Runtime &rt) {
    using namespace gt::core;
    auto reg = [&rt](std::string lib, std::uint32_t nid,
                     std::function<void(psprecomp::Runtime &, psprecomp::AllegrexContext &)> fn) {
        gt::core::hle_register(rt, std::move(lib), nid, std::move(fn));
    };
    // ---------- HLE: GE ----------
    reg("sceGe_user", 0xE47E40E4u, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0x04000000u); });
    reg("sceGe_user", 0x1F6752ADu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 2u * 1024u * 1024u); });
    reg("sceGe_user", 0xA4FC06A4u, [](Runtime &rt, AllegrexContext &ctx) {
        const std::uint32_t ptr = ctx.gpr[4];
        if (ptr == 0u || !rt.memory().contains(ptr, 16u)) {
            ctx.set_gpr(2, 0x80000103u);
            return;
        }
        GeCallbackRecord rec{};
        rec.signal_func = load_code_address(rt, ptr + 0u);
        rec.signal_arg = rt.memory().load32(ptr + 4u);
        rec.finish_func = load_code_address(rt, ptr + 8u);
        rec.finish_arg = rt.memory().load32(ptr + 12u);
        int id = 0;
        while (id < 16 && g_ge_callbacks.count(id)) ++id;
        if (id >= 16) {
            ctx.set_gpr(2, 0x80000022u);
            return;
        }
        g_ge_callbacks[id] = rec;
        log_line("[ge] SetCallback cbid=" + std::to_string(id) +
                 " signal=" + hex32(rec.signal_func) + "/" + hex32(rec.signal_arg) +
                 " finish=" + hex32(rec.finish_func) + "/" + hex32(rec.finish_arg));
        ctx.set_gpr(2, static_cast<std::uint32_t>(id));
    });
    reg("sceGe_user", 0x05DB22CEu, [](Runtime &, AllegrexContext &ctx) {
        const int id = static_cast<int>(ctx.gpr[4]);
        g_ge_callbacks.erase(id);
        ctx.set_gpr(2, 0u);
    });
    reg("sceGe_user", 0xAB49E76Au, [](Runtime &rt, AllegrexContext &ctx) {
        const std::uint32_t list = ctx.gpr[4];
        const std::uint32_t stall = ctx.gpr[5];
        const std::uint32_t cbid = ctx.gpr[6];
        const std::uint32_t arg = ctx.gpr[7];
        if (!g_first_ge_seen) {
            notify_first_ge(rt, ctx, list, stall, cbid, arg);
            if (g_stop_on_first_ge) {
                rt.stop("first sceGeListEnQueue reached");
                ctx.set_gpr(2, 0x35000000u);
                return;
            }
        }
        if (!g_ge_ops.enqueue) {
            static std::uint32_t next_list_id = 0x35000000u;
            ctx.set_gpr(2, next_list_id++);
            return;
        }
        const int cbid_signed = static_cast<std::int32_t>(cbid);
        const bool verbose = std::getenv("GT_VERBOSE_GE") != nullptr;
        if (verbose) log_line("[gecall] enqueue list=" + hex32(list) + " us=" + std::to_string(virtual_time_us()));
        if (const char *dump_path = std::getenv("GT_DUMP_GE_LIST")) {
            if (const std::uint8_t *p = rt.memory().raw_pointer(list, 0x10000u)) {
                std::ofstream f(dump_path, std::ios::binary | std::ios::trunc);
                f.write(reinterpret_cast<const char *>(p), 0x10000u);
                f.close();
            }
        }
        const int id = g_ge_ops.enqueue(list, stall,
                                        cbid_signed >= 0 && cbid_signed < 16 ? cbid_signed : -1, arg, false);
        ctx.set_gpr(2, static_cast<std::uint32_t>(id));
        if (id >= 0) {
            if (g_ge_ops.run) g_ge_ops.run();
            if (verbose) log_line("[gecall] enqueue done id=" + std::to_string(id));
            drain_ge_callbacks(rt, ctx);
        }
    });
    reg("sceGe_user", 0xB287BD61u, [](Runtime &rt, AllegrexContext &ctx) {
        if (!g_ge_ops.draw_sync) { ctx.set_gpr(2, 0u); return; }
        const int rc = g_ge_ops.draw_sync(static_cast<int>(ctx.gpr[4]));
        drain_ge_callbacks(rt, ctx);
        ctx.set_gpr(2, static_cast<std::uint32_t>(rc));
    });
    reg("sceGe_user", 0x03444EB4u, [](Runtime &rt, AllegrexContext &ctx) {
        if (!g_ge_ops.list_sync) { ctx.set_gpr(2, 0u); return; }
        const int rc = g_ge_ops.list_sync(static_cast<int>(ctx.gpr[4]), static_cast<int>(ctx.gpr[5]));
        drain_ge_callbacks(rt, ctx);
        ctx.set_gpr(2, static_cast<std::uint32_t>(rc));
    });
}
}
