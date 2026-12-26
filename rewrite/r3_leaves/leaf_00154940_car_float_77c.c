/* GT PSP EBOOT 0x00154940 - car float +0x77c when 0x154904 holds, else zero. */
#include "r3_leaves.h"

float leaf_00154940_car_float_77c(const R3CarHolder *self)
{
    if (r3_fn_00154904(self) != 0u)
        return GT_LOAD_P(R3CarPhysics, self->car)->float_77C;
    return 0.0f;
}
