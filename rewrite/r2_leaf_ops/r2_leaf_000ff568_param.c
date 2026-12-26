/* GT PSP EBOOT 0x000ff568 - leaf operation */
#include "r2_leaf_ops.h"
float r2_leaf_000ff568_param(float value, float value_b, R2LeafOpObjAA *self, u32 value_c_word)
{
  u8 value_c = (u8) value_c_word;
  float amount;
  value = gt_fpu_sub(value, value_b);
  if (value_c == '\0')
  {
    amount = self->float_14;
    if (gt_fpu_mul(amount, 0.5f) < value)
    {
      value = gt_fpu_sub(value, amount);
    }
    else
      if (value < gt_fpu_neg(gt_fpu_mul(amount, 0.5f)))
    {
      value = gt_fpu_add(value, amount);
    }
  }
  return value;
}

