/* GT PSP EBOOT 0x000b75c4 - leaf operation */
#include "r2_leaf_ops.h"
float r2_leaf_000b75c4_op(float value, float value_b, R2LeafOpObjE *self)
{
  return gt_fpu_add(value, gt_fpu_mul(gt_fpu_mul((float) self->u16_68, 3.0517578e-05f), gt_fpu_sub(value_b, value)));
}

