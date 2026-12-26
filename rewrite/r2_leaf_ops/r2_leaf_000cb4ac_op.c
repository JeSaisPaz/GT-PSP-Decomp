/* GT PSP EBOOT 0x000cb4ac - leaf operation */
#include "r2_leaf_ops.h"
float r2_leaf_000cb4ac_op(float value, R2LeafOpObjA *self)
{
  float amount;
  float amount_b;
  amount_b = 1.0f;
  if (r2_bits_f32((u32) self->u32_2c) < value)
  {
    amount = r2_bits_f32((u32) self->u32_30);
    amount_b = 0.0f;
    if (value < amount)
    {
      amount_b = gt_fpu_mul(gt_fpu_sub(amount, value), gt_fpu_div(1.0f, gt_fpu_sub(amount, r2_bits_f32((u32) self->u32_2c))));
    }
  }
  return amount_b;
}

