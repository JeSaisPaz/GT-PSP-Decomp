/* GT PSP EBOOT 0x000b923c - leaf operation */
#include "r2_leaf_ops.h"
float r2_leaf_000b923c_op(float value, R2LeafOpObjG *self)
{
  float amount;
  amount = gt_fpu_add(gt_fpu_mul(gt_fpu_cvt_s_w((s32) self->s8_1), 0.01f), 1.0f);
  if (amount < 0.1f)
  {
    amount = 0.1f;
  }
  return gt_fpu_mul(amount, value);
}

