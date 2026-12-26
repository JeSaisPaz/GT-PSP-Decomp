#include "hle/hle.hpp"
namespace gt::hle {
void register_rtc(psprecomp::Runtime &rt) {
    using namespace gt::core;
    auto reg = [&rt](std::string lib, std::uint32_t nid,
                     std::function<void(psprecomp::Runtime &, psprecomp::AllegrexContext &)> fn) {
        gt::core::hle_register(rt, std::move(lib), nid, std::move(fn));
    };
        // RTC: tick is microseconds since 0001-01-01; anchor at 2009-09-09 + virtual time.
        auto rtc_base_tick = []() -> std::uint64_t {
            // 2009-09-09 00:00:00 UTC in days since 0001-01-01 (1970-01-01 is 719162 days).
            return (719162ull + 14611ull) * 86400000000ull;
        };
        auto rtc_write_date = [](Runtime &rt, std::uint32_t date_addr, std::uint64_t tick) {
            if (date_addr == 0u || !rt.memory().contains(date_addr, 16u)) return;
            const std::uint64_t days_since_0001 = tick / 86400000000ull;
            std::uint64_t rem = tick % 86400000000ull;
            const std::uint64_t microseconds = rem % 1000000ull;
            rem /= 1000000ull;
            const std::uint32_t second = static_cast<std::uint32_t>(rem % 60u);
            rem /= 60u;
            const std::uint32_t minute = static_cast<std::uint32_t>(rem % 60u);
            const std::uint32_t hour = static_cast<std::uint32_t>(rem / 60u);
            // civil_from_days (Hinnant), days since 1970-01-01.
            const std::int64_t z = static_cast<std::int64_t>(days_since_0001) - 719162ll + 719468ll;
            const std::int64_t era = (z >= 0 ? z : z - 146096) / 146097;
            const std::uint32_t doe = static_cast<std::uint32_t>(z - era * 146097);
            const std::uint32_t yoe = (doe - doe / 1460u + doe / 36524u - doe / 146096u) / 365u;
            const std::int64_t y = static_cast<std::int64_t>(yoe) + era * 400;
            const std::uint32_t doy = doe - (365u * yoe + yoe / 4u - yoe / 100u);
            const std::uint32_t mp = (5u * doy + 2u) / 153u;
            const std::uint32_t day = doy - (153u * mp + 2u) / 5u + 1u;
            const std::uint32_t month = mp + (mp < 10u ? 3u : -9u);
            const std::uint32_t year = static_cast<std::uint32_t>(y + (month <= 2u ? 1 : 0));
            rt.memory().store16(date_addr + 0u, static_cast<std::uint16_t>(year));
            rt.memory().store16(date_addr + 2u, static_cast<std::uint16_t>(month));
            rt.memory().store16(date_addr + 4u, static_cast<std::uint16_t>(day));
            rt.memory().store16(date_addr + 6u, static_cast<std::uint16_t>(hour));
            rt.memory().store16(date_addr + 8u, static_cast<std::uint16_t>(minute));
            rt.memory().store16(date_addr + 10u, static_cast<std::uint16_t>(second));
            rt.memory().store32(date_addr + 12u, static_cast<std::uint32_t>(microseconds));
        };
        reg("sceRtc", 0x3F7AD767u, [rtc_base_tick](Runtime &rt, AllegrexContext &ctx) {
            if (ctx.gpr[4] != 0u && rt.memory().contains(ctx.gpr[4], 8u)) {
                const std::uint64_t t = rtc_base_tick() + virtual_time_us();
                rt.memory().store32(ctx.gpr[4], static_cast<std::uint32_t>(t));
                rt.memory().store32(ctx.gpr[4] + 4u, static_cast<std::uint32_t>(t >> 32u));
            }
            ctx.set_gpr(2, 0u);
        });
        reg("sceRtc", 0xE7C27D1Bu, [rtc_base_tick, rtc_write_date](Runtime &rt, AllegrexContext &ctx) {
            rtc_write_date(rt, ctx.gpr[4], rtc_base_tick() + virtual_time_us());
            ctx.set_gpr(2, 0u);
        });
        reg("sceRtc", 0x34885E0Du, [](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t src = ctx.gpr[4], dst = ctx.gpr[5];
            if (src != 0u && dst != 0u && rt.memory().contains(src, 8u) && rt.memory().contains(dst, 8u)) {
                const std::uint64_t t = static_cast<std::uint64_t>(rt.memory().load32(src)) |
                    (static_cast<std::uint64_t>(rt.memory().load32(src + 4u)) << 32u);
                rt.memory().store32(dst, static_cast<std::uint32_t>(t));
                rt.memory().store32(dst + 4u, static_cast<std::uint32_t>(t >> 32u));
            }
            ctx.set_gpr(2, 0u);
        });
        reg("sceRtc", 0x011F03C1u, [rtc_base_tick](Runtime &, AllegrexContext &ctx) {
            // u64 sceRtcGetAccumulativeTime(void): the tick comes back in v0:v1, a0 is not an argument.
            const std::uint64_t t = rtc_base_tick() + virtual_time_us();
            ctx.set_gpr(2, static_cast<std::uint32_t>(t));
            ctx.set_gpr(3, static_cast<std::uint32_t>(t >> 32u));
        });
        reg("sceRtc", 0x7ED29E40u, [rtc_write_date](Runtime &rt, AllegrexContext &ctx) {
            const std::uint32_t date = ctx.gpr[4], tick_addr = ctx.gpr[5];
            if (tick_addr != 0u && rt.memory().contains(tick_addr, 8u)) {
                const std::uint64_t t = static_cast<std::uint64_t>(rt.memory().load32(tick_addr)) |
                    (static_cast<std::uint64_t>(rt.memory().load32(tick_addr + 4u)) << 32u);
                rtc_write_date(rt, date, t);
            }
            ctx.set_gpr(2, 0u);
        });


}
}
