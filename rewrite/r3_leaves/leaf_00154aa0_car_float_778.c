/* GT PSP EBOOT 0x00154AA0 - car float +0x778 when 0x154904 holds, else 1.0. */
#include "r3_leaves.h"

float leaf_00154aa0_car_float_778(const R3CarHolder *self)
{
    if (r3_fn_00154904(self) != 0u)
        return GT_LOAD_P(R3CarPhysics, self->car)->float_778;
    return 1.0f;
}
