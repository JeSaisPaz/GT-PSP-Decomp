/* GT PSP EBOOT 0x001512b4 - spec+0x00 + spec+0x70. */
#include "r3_leaves.h"

float leaf_001512b4_object_float_sum_0_70(R3LeafOwnerC *self)
{
  return gt_fpu_add(GT_LOAD_P(R3CarSpec, self->object)->value_00, GT_LOAD_P(R3CarSpec, self->object)->value_70);
}

