/* GT PSP EBOOT 0x0015cfa4 - half of object's +0x18 float, negated when mode is below 2. */
#include "r3_leaves.h"

float leaf_0015cfa4_half_signed(const R3Object14 *self, s32 mode)
{
    float half = r3_mul(self->y_18, 0.5f);
    if (mode < 2)
        half = gt_fpu_neg(half);
    return half;
}
