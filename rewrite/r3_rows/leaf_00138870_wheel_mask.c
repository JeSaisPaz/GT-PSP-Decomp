/* GT PSP EBOOT 0x00138870 - build a 4-bit mask from each wheel's +0xC8 against the spec row table. */
#include "r3_rows.h"

u32 leaf_00138870_wheel_mask(R3CarHolder *self, u32 mask)
{
    const float *row_values = &GT_LOAD_P(R3CarSpec, self->spec)->values_330[13];
    u32 bit = 1u;
    u32 index;

    for (index = 0u; index < 4u; ++index) {
        const R3WheelState *wheel = r3_fn_00151300(self, index);
        u32 half = index >> 1;

        if (wheel->value_C8 < row_values[half * 29u])
            mask |= bit;
        bit <<= 1;
    }
    return mask;
}
