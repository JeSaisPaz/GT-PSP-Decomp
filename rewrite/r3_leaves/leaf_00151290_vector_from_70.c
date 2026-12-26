/* GT PSP EBOOT 0x00151290 - out = {0, -y, -x} from object(+0xC)'s +0x70 (x) and +0x74 (y). */
#include "r3_leaves.h"

void leaf_00151290_vector_from_70(R3SpecHolderC *self, float *out)
{
    R3CarSpec *object = GT_LOAD_P(R3CarSpec, self->spec);
    out[0] = 0.0f;
    out[1] = gt_fpu_neg(object->value_74);
    out[2] = gt_fpu_neg(object->value_70);
}
