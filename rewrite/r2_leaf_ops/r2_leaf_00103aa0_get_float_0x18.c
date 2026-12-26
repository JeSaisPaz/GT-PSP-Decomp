/* GT PSP EBOOT 0x00103aa0 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_00103aa0_get_float_0x18(R2LeafOpObjAA *self)
{
  s32 value;
  value = (gt_fpu_trunc_w(gt_fpu_div(self->float_18, self->float_14)) - gt_fpu_trunc_w(gt_fpu_div(GT_LOAD_P(R2LeafOpObjAA, self->ptr_24)->float_4, self->float_14))) + (-1);
  if (value < 1)
  {
    value = 1;
  }
  return value;
}

