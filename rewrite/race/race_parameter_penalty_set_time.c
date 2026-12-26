/* GT PSP EBOOT 0x000EB554 - set one penalty-time column (kind 0..50) clamped per kind. */
/* gt-local-literal: column metadata derived from the original switch, never escapes */
#include "race.h"

extern const s32 race_penalty_bounds_00485f6c[][2];

void race_parameter_penalty_set_time(u8 *block, u32 kind, s32 value)
{
    static const u8 field[51] = {
        10, 11, 12, 14, 16, 17, 18, 20, 22, 23, 24, 26,
        108, 109, 110, 112, 28, 29, 9, 8, 4, 5, 6, 1,
        2, 122, 123, 30, 31, 32, 102, 104, 107, 105, 106, 115,
        114, 116, 118, 124, 120, 33, 100, 101, 34, 35, 121, 126,
        127, 128, 129,
    };
    static const u8 wide[51] = {
        0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1,
        0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0,
        0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0,
    };
    static const u8 swap[51] = {
        0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1,
        0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0,
        0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0,
    };
    s32 v;

    block[0x92] = 1;
    if (kind >= 51u || value < 0)
        return;
    v = value;
    if (v < race_penalty_bounds_00485f6c[kind][0]) v = race_penalty_bounds_00485f6c[kind][0];
    if (v > race_penalty_bounds_00485f6c[kind][1]) v = race_penalty_bounds_00485f6c[kind][1];
    if (wide[kind]) {
        u16 h = (u16)v;
        if (swap[kind]) h = be16_store(h);
        block[field[kind]] = (u8)h;
        block[field[kind] + 1] = (u8)(h >> 8);
    } else {
        block[field[kind]] = (u8)v;
    }
}
