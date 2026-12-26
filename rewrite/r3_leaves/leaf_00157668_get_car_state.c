/* GT PSP EBOOT 0x00157668 - expose the car tail pair and globals when the car is in the expected state. */
#include "r3_leaves.h"

u32 leaf_00157668_get_car_state(const R3CarHolder *self, float *out784, float *out788,
                                u32 *out5c4, u32 *out5c8)
{
    if (r3_fn_0015759c(self) == 0u || r3_global_004ef5a0 == 0u)
        return 0u;
    if (GT_LOAD_P(R3CarPhysics, self->car)->mode_03 == 2)
        return 0u;
    if (GT_LOAD_P(R3CarPhysics, self->car)->byte_0E != 0u)
        return 0u;
    if (GT_LOAD_P(R3CarPhysics, self->car)->value_564 != 1.0f && GT_LOAD_P(R3CarPhysics, self->car)->word_778 != 0u) {
        *out784 = GT_LOAD_P(R3CarPhysics, self->car)->tail_784[0];
        *out788 = GT_LOAD_P(R3CarPhysics, self->car)->tail_784[1];
        *out5c4 = r3_global_004ef5c4;
        *out5c8 = r3_global_004ef5c8;
        return 1u;
    }
    return 0u;
}
