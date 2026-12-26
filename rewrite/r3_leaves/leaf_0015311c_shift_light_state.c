/* GT PSP EBOOT 0x0015311c - shift light from record+0x1478 when owner+0x737 is 1; *out = 0. */
#include "r3_leaves.h"

float leaf_0015311c_shift_light_state(R3LeafStateSetup *self, u32 *out)
{
    float result = 0.0f;
    *out = 0u;
    if (GT_LOAD_P(R3CarPhysics, self->owner)->byte_737 == 1u)
        result = GT_LOAD_P(R3CarSpec, self->setup)->shift_light_1478;
    return result;
}
