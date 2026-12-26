/* GT PSP EBOOT 0x000EB470 - set one per-row penalty level (kind 0..6), clamped to 0..250. */
/* gt-local-literal: kind-to-column map derived from the original switch, never escapes */
#include "race.h"

void race_parameter_penalty_set_level(u8 *block, u32 kind, s32 value)
{
    static const u8 field_of_kind[7] = { 1, 2, 3, 4, 0, 5, 6 };
    u32 row;

    block[0x92] = 1;
    if (kind >= 7u || value < 0)
        return;
    if (value > 250)
        value = 250;
    for (row = 0; row < 8u; row++)
        block[0x24 + row * 8 + field_of_kind[kind]] = (u8)value;
}
