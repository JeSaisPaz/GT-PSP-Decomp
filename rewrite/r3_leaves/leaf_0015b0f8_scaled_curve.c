/* GT PSP EBOOT 0x0015B0F8 - evaluate the curve at holder+0x24 and scale by the float at +0x10. */
#include "r3_leaves.h"

float leaf_0015b0f8_scaled_curve(float value, R3CurveHolder *self)
{
    return r3_mul(r3_fn_001428c0(value, &self->curve_24), self->scale_10);
}
