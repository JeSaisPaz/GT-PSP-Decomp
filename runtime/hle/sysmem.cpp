#include "hle/hle.hpp"
namespace gt::hle {
void register_sysmem(psprecomp::Runtime &rt) {
    using namespace gt::core;
    auto reg = [&rt](std::string lib, std::uint32_t nid,
                     std::function<void(psprecomp::Runtime &, psprecomp::AllegrexContext &)> fn) {
        gt::core::hle_register(rt, std::move(lib), nid, std::move(fn));
    };
        reg("SysMemUserForUser", 0x7591C7DBu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("SysMemUserForUser", 0xF77D77CBu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("SysMemUserForUser", 0x91DE343Cu, [](Runtime &, AllegrexContext &ctx) { ctx.set_gpr(2, 0u); });
        reg("SysMemUserForUser", 0xA291F107u, [](Runtime &, AllegrexContext &ctx) {
            std::uint32_t best = 0u;
            for (const auto &r : g_user_free)
                if (r.first < g_user_mem_end) best = std::max(best, r.second - r.first);
            ctx.set_gpr(2, best);
        });
        reg("SysMemUserForUser", 0xF919F628u, [](Runtime &, AllegrexContext &ctx) {
            ctx.set_gpr(2, user_mem_free_bytes());
        });
        reg("SysMemUserForUser", 0x13A5ABEFu, [](Runtime &rt, AllegrexContext &ctx) {
            log_line("[sysmem] printf: " + rt.memory().read_c_string(ctx.gpr[4], 512u));
            ctx.set_gpr(2, 0u);
        });
        reg("SysMemUserForUser", 0x237DBD4Fu, [](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t partition = ctx.gpr[4];
            const std::uint32_t name_addr = ctx.gpr[5];
            const std::uint32_t type = ctx.gpr[6];
            const std::uint32_t size = ctx.gpr[7];
            std::uint32_t a4 = ctx.gpr[8];
            if (a4 == 0u && ctx.gpr[29] != 0u && rt.memory().contains(ctx.gpr[29] + 16u, 4u))
                a4 = rt.memory().load32(ctx.gpr[29] + 16u);
            const std::string name = name_addr != 0u ? rt.memory().read_c_string(name_addr, 128u) : "";
            log_line("[sysmem] alloc partition name=" + name + " type=" + std::to_string(type) +
                     " size=" + hex32(size) + " a4=" + hex32(a4));
            if (partition != 2u && partition != 6u) { ctx.set_gpr(2, 0x800200D2u); return; }
            if (name_addr == 0u || size == 0u || type > 4u) { ctx.set_gpr(2, 0x80020190u); return; }
            std::uint32_t addr = 0u;
            std::uint32_t actual = align_up_pow2(size, 16u);
            if (type == 0u) {
                addr = user_mem_alloc(size, false, 16u, 16u);
            } else if (type == 1u) {
                addr = user_mem_alloc(size, true, 16u, 16u);
            } else if (type == 2u) {
                addr = user_mem_alloc_at(align_down_pow2(a4, 0x100u), size);
            } else {
                if (a4 == 0u || (a4 & (a4 - 1u)) != 0u) { ctx.set_gpr(2, 0x800200D2u); return; }
                actual = align_up_pow2(size, 0x100u);
                addr = user_mem_alloc(size, type == 4u, a4, 0x100u);
            }
            if (addr == 0u) { log_line("[sysmem] alloc partition failed"); ctx.set_gpr(2, 0x80020190u); return; }
            if (rt.memory().contains(addr, actual)) rt.memory().zero(addr, actual);
            const std::uint32_t uid = alloc_kernel_uid();
            g_partitions.blocks.emplace(static_cast<std::int32_t>(uid), PartitionBlock{name, addr, actual});
            log_line("[sysmem] alloc partition uid=" + std::to_string(uid) + " name=" + name +
                     " addr=" + hex32(addr) + " size=" + hex32(actual));
            ctx.set_gpr(2, uid);
        });
        reg("SysMemUserForUser", 0x9D9A5BA1u, [](Runtime &, AllegrexContext &ctx) {
            const auto it = g_partitions.blocks.find(static_cast<std::int32_t>(ctx.gpr[4]));
            ctx.set_gpr(2, it == g_partitions.blocks.end() ? 0u : it->second.address);
        });
        reg("SysMemUserForUser", 0xB6D61D02u, [](Runtime &, AllegrexContext &ctx) {
            const auto it = g_partitions.blocks.find(static_cast<std::int32_t>(ctx.gpr[4]));
            if (it == g_partitions.blocks.end()) { ctx.set_gpr(2, 0x800200CBu); return; }
            user_mem_add_free(it->second.address, it->second.address + it->second.size);
            g_partitions.blocks.erase(it);
            ctx.set_gpr(2, 0u);
        });
        reg("SysMemUserForUser", 0xFE707FDFu, [](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t name_addr = ctx.gpr[4];
            const std::uint32_t type = ctx.gpr[5];
            const std::uint32_t size = ctx.gpr[6];
            const std::uint32_t params = ctx.gpr[7];
            const std::string name = name_addr != 0u ? rt.memory().read_c_string(name_addr, 128u) : "";
            if (name_addr == 0u || size == 0u || type > 1u) { ctx.set_gpr(2, 0x80020190u); return; }
            if (params != 0u && rt.memory().contains(params, 4u) && rt.memory().load32(params) != 4u) {
                ctx.set_gpr(2, 0x800200D2u); return;
            }
            const std::uint32_t actual = align_up_pow2(size, 16u);
            const std::uint32_t addr = user_mem_alloc(size, type == 1u, 16u, 16u);
            if (addr == 0u) { log_line("[sysmem] alloc memblock failed name=" + name + " size=" + hex32(size) +
                                            " free=" + hex32(user_mem_free_bytes())); ctx.set_gpr(2, 0x80020190u); return; }
            if (rt.memory().contains(addr, actual)) rt.memory().zero(addr, actual);
            const std::uint32_t uid = alloc_kernel_uid();
            g_memblk.blocks.emplace(static_cast<std::int32_t>(uid), MemoryBlock{addr, actual});
            log_line("[sysmem] alloc memblock uid=" + std::to_string(uid) + " name=" + name +
                     " addr=" + hex32(addr) + " size=" + hex32(actual));
            ctx.set_gpr(2, uid);
        });
        reg("SysMemUserForUser", 0xDB83A952u, [](Runtime &rt, AllegrexContext &ctx) {
            const auto it = g_memblk.blocks.find(static_cast<std::int32_t>(ctx.gpr[4]));
            if (it != g_memblk.blocks.end() && ctx.gpr[5] != 0u && rt.memory().contains(ctx.gpr[5], 4u))
                rt.memory().store32(ctx.gpr[5], it->second.address);
            ctx.set_gpr(2, 0u);
        });
        reg("SysMemUserForUser", 0x50F61D8Au, [](Runtime &, AllegrexContext &ctx) {
            const auto it = g_memblk.blocks.find(static_cast<std::int32_t>(ctx.gpr[4]));
            if (it != g_memblk.blocks.end()) {
                user_mem_add_free(it->second.address, it->second.address + it->second.size);
                g_memblk.blocks.erase(it);
                ctx.set_gpr(2, 0u);
            } else {
                ctx.set_gpr(2, 0x800200CBu);
            }
        });
}
}
