/* GT PSP EBOOT 0x001512c8 - spec+0x04 minus spec+0x70. */
#include "r3_leaves.h"

float leaf_001512c8_object_float_diff_4_70(R3LeafOwnerC *self)
{
  return gt_fpu_sub(GT_LOAD_P(R3CarSpec, self->object)->value_04, GT_LOAD_P(R3CarSpec, self->object)->value_70);
}

