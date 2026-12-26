/* GT PSP EBOOT 0x001511e0 - out = {v.x, v.z, -v.y} of object(+0x14)+0x14. */
#include "r3_leaves.h"

void leaf_001511e0_vector_from_14(R3Object14Holder *self, float *out)
{
    R3Object14 *v = GT_LOAD_P(R3Object14, self->object);
    out[0] = v->x_14;
    out[1] = v->z_1C;
    out[2] = gt_fpu_neg(v->y_18);
}
