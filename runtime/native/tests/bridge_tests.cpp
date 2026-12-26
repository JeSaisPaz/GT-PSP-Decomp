// Native <-> recompiled bridge (recomp_bridge.hpp): argument and result classes in both directions,
// callbacks through native and guest addresses, nesting, a blocking import and a spin-wait in recompiled
// code. The recompiled functions below are hand-written in the shape psp_recomp generates: state in ctx,
// calls leave through ctx.pc, every return point is an entry.
#include "arena_preinit.h"
extern "C" {
#include "bridge_natives.h"
}
#include "crash_report.hpp"
#include "gt_native_fn.h"
#include "guest_ram.hpp"
#include "native_host.hpp"
#include "native_kernel.hpp"
#include "recomp_bridge.hpp"

#include "core/core.hpp"
#include "hle/hle.hpp"

#include <bit>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>

using psprecomp::AllegrexContext;
using psprecomp::Runtime;

static int g_failures = 0;
#define CHECK(cond)                                                                    \
    do {                                                                               \
        if (!(cond)) {                                                                 \
            std::fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); \
            ++g_failures;                                                              \
        }                                                                              \
    } while (0)

namespace {
enum : unsigned { v0 = 2, v1, a0, a1, a2, a3, t0, t1, t2, t3, s0 = 16, s1, sp = 29, ra = 31 };

std::uint32_t load(const AllegrexContext &c, std::uint32_t off) { std::uint32_t v; std::memcpy(&v, reinterpret_cast<void *>(static_cast<std::uintptr_t>(c.gpr[sp] + off)), 4); return v; }
void store_at(std::uint32_t a, std::uint32_t v) { std::memcpy(reinterpret_cast<void *>(static_cast<std::uintptr_t>(a)), &v, 4); }
void call(AllegrexContext &c, std::uint32_t target, std::uint32_t ret) { c.gpr[ra] = ret; c.pc = target; }
void leave(AllegrexContext &c) { c.pc = c.gpr[ra]; }

void r_mix10(Runtime &, AllegrexContext &c)
{
    std::uint32_t s = 0;
    for (std::uint32_t i = 0; i < 8u; ++i) s += (i + 1u) * c.gpr[a0 + i];
    c.gpr[v0] = s + 9u * load(c, 0) + 10u * load(c, 4);
    leave(c);
}
void r_fmix(Runtime &, AllegrexContext &c)
{
    c.fpr[0] = static_cast<float>(static_cast<std::int32_t>(c.gpr[a0])) + 2.0f * c.fpr[12] + 4.0f * c.fpr[13] +
               8.0f * static_cast<float>(static_cast<std::int32_t>(c.gpr[a1]));
    leave(c);
}
void r_add64(Runtime &, AllegrexContext &c) // a in a0, b in the pair a2:a3, c in t0:t1
{
    const auto pair = [&](unsigned r) { return c.gpr[r] | static_cast<std::uint64_t>(c.gpr[r + 1]) << 32u; };
    const std::uint64_t r = c.gpr[a0] + pair(a2) + 2u * pair(t0);
    c.gpr[v0] = static_cast<std::uint32_t>(r);
    c.gpr[v1] = static_cast<std::uint32_t>(r >> 32u);
    leave(c);
}
void r_out(Runtime &, AllegrexContext &c)
{
    store_at(c.gpr[a0], c.gpr[a1]);
    store_at(c.gpr[a0] + 4u, c.gpr[a2]);
    leave(c);
}
void r_apply(Runtime &, AllegrexContext &c)
{
    if (c.pc == BT_APPLY) {
        c.gpr[sp] -= 16u;
        store_at(c.gpr[sp], c.gpr[ra]);
        const std::uint32_t fn = c.gpr[a0];
        c.gpr[a0] = c.gpr[a1];
        call(c, fn, BT_APPLY + 4u);
        return;
    }
    c.gpr[v0] += 1u;
    c.gpr[ra] = load(c, 0);
    c.gpr[sp] += 16u;
    leave(c);
}
constexpr std::uint32_t kDelayThread = GT_GUEST_VA(0x00476988u);
void r_sleep(Runtime &, AllegrexContext &c)
{
    if (c.pc == BT_SLEEP) {
        c.gpr[sp] -= 16u;
        store_at(c.gpr[sp], c.gpr[ra]);
        store_at(c.gpr[sp] + 4u, c.gpr[s0]);
        c.gpr[s0] = 0x12340000u + c.gpr[a0];
        call(c, kDelayThread, BT_SLEEP + 4u);
        return;
    }
    c.gpr[v0] = c.gpr[s0] + c.gpr[v0]; // sceKernelDelayThread returns 0
    c.gpr[s0] = load(c, 4);
    c.gpr[ra] = load(c, 0);
    c.gpr[sp] += 16u;
    leave(c);
}
void r_spin(Runtime &rt, AllegrexContext &c)
{
    std::uint32_t transfers = 0;
    for (;;) {
        std::uint32_t flag;
        std::memcpy(&flag, reinterpret_cast<void *>(static_cast<std::uintptr_t>(c.gpr[a0])), 4);
        if (flag != 0u) break;
        if (++transfers >= 2048u) {
            transfers = 0u;
            c.pc = BT_SPIN + 4u;
            if (!rt.loop_edge(c)) return;
        }
    }
    c.gpr[v0] = 77u;
    leave(c);
}
void r_nest(Runtime &rt, AllegrexContext &c) // 10 + bn_nest(depth)
{
    if (c.pc == BT_NEST) {
        if (rt.raw_hook_prologue(c, BT_NEST)) return;
        c.gpr[sp] -= 16u;
        store_at(c.gpr[sp], c.gpr[ra]);
        call(c, BN_NEST, BT_NEST + 4u);
        return;
    }
    c.gpr[v0] += 10u;
    c.gpr[ra] = load(c, 0);
    c.gpr[sp] += 16u;
    leave(c);
}
// Calls every native function and returns one bit per correct result.
void r_driver(Runtime &, AllegrexContext &c)
{
    switch (c.pc - BT_DRIVER) {
    case 0:
        c.gpr[sp] -= 32u;
        store_at(c.gpr[sp] + 28u, c.gpr[ra]);
        store_at(c.gpr[sp] + 24u, c.gpr[s0]);
        c.gpr[s0] = 0u;
        for (std::uint32_t i = 0; i < 8u; ++i) c.gpr[a0 + i] = i + 1u;
        store_at(c.gpr[sp], 9u);
        store_at(c.gpr[sp] + 4u, static_cast<std::uint32_t>(-10));
        call(c, BN_MIX10, BT_DRIVER + 4u);
        return;
    case 4:
        c.gpr[s0] |= c.gpr[v0] == static_cast<std::uint32_t>(185) ? 1u : 0u;
        c.gpr[a0] = 1u;
        c.fpr[12] = 0.5f;
        c.fpr[13] = 0.25f;
        c.gpr[a1] = 3u;
        call(c, BN_FMIX, BT_DRIVER + 8u);
        return;
    case 8:
        c.gpr[s0] |= c.fpr[0] == 27.0f ? 2u : 0u;
        c.gpr[a0] = 1u;
        c.gpr[a1] = 0xDEADu; // skipped by the 64-bit pair
        c.gpr[a2] = 2u;
        c.gpr[a3] = 1u;
        c.gpr[t0] = 0x30u;
        c.gpr[t1] = 0x70u;
        call(c, BN_ADD64, BT_DRIVER + 12u);
        return;
    case 12:
        c.gpr[s0] |= c.gpr[v0] == 0x63u && c.gpr[v1] == 0xE1u ? 4u : 0u;
        c.gpr[a0] = c.gpr[sp] + 8u;
        c.gpr[a1] = static_cast<std::uint32_t>(-5);
        c.gpr[a2] = 200u;
        call(c, BN_OUT, BT_DRIVER + 16u);
        return;
    default:
        c.gpr[s0] |= load(c, 8) == static_cast<std::uint32_t>(-5) && load(c, 12) == 200u ? 8u : 0u;
        c.gpr[v0] = c.gpr[s0];
        c.gpr[s0] = load(c, 24);
        c.gpr[ra] = load(c, 28);
        c.gpr[sp] += 32u;
        leave(c);
    }
}
} // namespace

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    if (const gt_arena_status st = gt_arena_verify_preinit(64ull << 20); st != GT_ARENA_OK) {
        std::fprintf(stderr, "arena reserve failed: %s\n", gt_arena_status_str(st));
        return 1;
    }
    const auto log_path = std::filesystem::temp_directory_path() / ("gt_native_bridge_tests_" + std::to_string(::getpid()) + ".log");
    gt::native::GuestMappings mappings;
    auto rt = gt::native::make_arena_runtime(gt::native::kHleRamSmall, &mappings);
    gt::native::NativeHost host(*rt);
    gt::core::g_log.open(log_path);
    gt::native::install_crash_report();

#define FN(name, addr, sig) {addr, reinterpret_cast<const void *>(&name), sig}
    const GtNativeFnEntry table[] = {
        FN(bt_mix10, BT_MIX10, "iiiiiiiiiii"), FN(bt_fmix, BT_FMIX, "fiffi"), FN(bt_add64, BT_ADD64, "lill"),
        FN(bt_out, BT_OUT, "vphB"), FN(bt_apply, BT_APPLY, "ipi"), FN(bt_sleep, BT_SLEEP, "ii"),
        FN(bt_spin, BT_SPIN, "ip"), FN(bt_nest, BT_NEST, "ii"), FN(bt_driver, BT_DRIVER, "i"),
        FN(bn_mix10, BN_MIX10, "iiiiiiiiiii"), FN(bn_fmix, BN_FMIX, "fiffi"), FN(bn_add64, BN_ADD64, "lill"),
        FN(bn_out, BN_OUT, "vphB"), FN(bn_triple, BN_TRIPLE, "ii"), FN(bn_nest, BN_NEST, "ii"),
        FN(bn_module_start, BN_START, "iip"), FN(bn_thread, BN_THREAD, "iip"), FN(bn_alarm, BN_ALARM, "ip"),
        FN(bn_triple, kDelayThread, nullptr), // an import entry; recompiled code reaches it as a stub address
    };
    CHECK(gt_native_fn_register(table, std::size(table)) == 0);
    gt::native::register_import_stubs(*rt);
    gt::hle::register_all(*rt);
    gt::native::register_native_functions(*rt);

    Runtime code(mappings.ram_size, mappings.storage);
    const struct { std::uint32_t pc; Runtime::RecompiledFunction fn; } units[] = {
        {BT_MIX10, r_mix10}, {BT_FMIX, r_fmix}, {BT_ADD64, r_add64}, {BT_OUT, r_out},
        {BT_APPLY, r_apply}, {BT_APPLY + 4u, r_apply}, {BT_SLEEP, r_sleep}, {BT_SLEEP + 4u, r_sleep},
        {BT_SPIN, r_spin}, {BT_SPIN + 4u, r_spin}, {BT_NEST, r_nest}, {BT_NEST + 4u, r_nest},
        {BT_DRIVER, r_driver}, {BT_DRIVER + 4u, r_driver}, {BT_DRIVER + 8u, r_driver},
        {BT_DRIVER + 12u, r_driver}, {BT_DRIVER + 16u, r_driver},
    };
    for (const auto &u : units) code.register_function(u.pc, u.fn, "recomp_unit_test");
    gt::native::RecompBridge bridge(code);
    const auto rejects = [&](const char *list) {
        try { bridge.select(list); } catch (const psprecomp::Error &) { return true; }
        return false;
    };
    CHECK(rejects("bogus") && rejects("08B00004") && rejects("0x08B00140")); // no line, no function, no unit
    bridge.select("all  # everything with a unit\n!08B00000-08B00020\n0x08B00000 - 0x08B00020\n");
    bridge.install();
    CHECK(bridge.stats().functions == 18u && bridge.stats().selected == 9u);

    gt::native::KernelBoot boot{};
    boot.entry = BN_START;
    gt::native::boot_kernel(*rt, boot);
    host.run();
    std::printf("  stop: %s\n", rt->stop_reason().c_str());

    const BridgeTestLog &l = bridge_test_log;
    CHECK(l.native_body_runs == 0u);
    CHECK(l.mix == 185);
    CHECK(l.fmix == 27.0f);
    CHECK(l.add64 == 0xE100000063ull);
    CHECK(l.out[0] == static_cast<std::uint32_t>(-5) && l.out[1] == 200u);
    CHECK(l.apply_native_ptr == 43 && l.apply_guest_ptr == 46);
    CHECK(l.call_guest_addr == 25);
    CHECK(l.nest == 76); // seven recompiled levels of 10, six native ones of 1
    CHECK(l.driver == 0xFu);
    CHECK(l.sleep == 0x12340000 + 1000);
    CHECK(l.other_thread_ticks == 4u);
    CHECK(l.spin == 77);
    CHECK(l.done == 1u);
    CHECK(bridge.stats().reached == 9u);
    CHECK(bridge.reached().front() == BT_MIX10 - GT_GUEST_LOAD_BASE);
    gt::core::g_log.close();
    std::filesystem::remove(log_path);
    std::printf("native_bridge_tests: %s (native->recompiled %llu, back %llu)\n", g_failures == 0 ? "ok" : "FAILED",
                static_cast<unsigned long long>(bridge.stats().to_recomp),
                static_cast<unsigned long long>(bridge.stats().to_native));
    return g_failures == 0 ? 0 : 1;
}
