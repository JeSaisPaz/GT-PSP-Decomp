/* GT PSP EBOOT 0x001408D4 - lookup the steering ratio from the level table for normal surface states. */
#include "r3_rows.h"

float leaf_001408d4_steering_ratio(float x, R3CarHolder *self)
{
    const R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
    s32 count;

    if (car->mode_03 == 2 || car->byte_0E != 0u)
        return x;
    count = (s32)(u32) r3_fn_001405d8(self, 2);
    if (count > 0) {
        s32 n = (s32)r3_fn_001404f8(self, 2, 0, 0);
        s32 clamped;

        if (n < 5)
            clamped = 0;
        else if (n < 51)
            clamped = n - 5;
        else
            clamped = 45;
        return r3_rows_table_004eeab0[clamped / 5];
    }
    return x;
}
