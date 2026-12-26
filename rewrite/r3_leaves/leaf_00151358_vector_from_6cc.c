/* GT PSP EBOOT 0x00151358 - out = {v.x, v.z, -v.y} of object(+0x8)+0x6CC. */
#include "r3_leaves.h"

void leaf_00151358_vector_from_6cc(R3CarHolder *self, float *out)
{
    R3CarPhysics *owner = GT_LOAD_P(R3CarPhysics, self->car);
    out[0] = owner->value_6CC;
    out[1] = owner->value_6D4;
    out[2] = gt_fpu_neg(owner->value_6D0);
}
