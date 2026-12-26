/* GT PSP EBOOT 0x0011c2a0 - leaf operation */
#include "r2_leaf_ops.h"
float r2_leaf_0011c2a0_param(float value, float value_b, float value_c, float value_d)
{
  float amount;
  amount = gt_fpu_add(value_d, value);
  if ((value < gt_fpu_neg(value_d)) || ((amount = gt_fpu_sub(value, value_d), value_d < value)))
  {
    value_c = gt_fpu_mul(gt_fpu_mul(amount, gt_fpu_div(1.0f, gt_fpu_sub(1.0f, value_d))), value_b);
  }
  return value_c;
}

