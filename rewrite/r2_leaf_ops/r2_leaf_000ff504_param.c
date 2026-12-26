/* GT PSP EBOOT 0x000ff504 - leaf operation */
#include "r2_leaf_ops.h"
float r2_leaf_000ff504_param(float value, R2LeafOpObjAA *self)
{
  float amount;
  amount = self->float_14;
  if (amount < value)
  {
    value = gt_fpu_sub(value, gt_fpu_mul(amount, gt_fpu_cvt_s_w(gt_fpu_trunc_w(gt_fpu_div(value, amount)))));
  }
  else
    if (value < 0.0f)
  {
    value = gt_fpu_sub(value, gt_fpu_mul(amount, gt_fpu_cvt_s_w(gt_fpu_trunc_w(gt_fpu_sub(gt_fpu_div(value, amount), 1.0f)))));
  }
  return value;
}

