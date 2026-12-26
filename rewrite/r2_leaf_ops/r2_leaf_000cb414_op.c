/* GT PSP EBOOT 0x000cb414 - leaf operation */
#include "r2_leaf_ops.h"
float r2_leaf_000cb414_op(float value, R2LeafOpObjA *self)
{
  float amount;
  float amount_b;
  float amount_c;
  amount_c = r2_bits_f32((u32) self->s32_14);
  amount = 0.0f;
  if ((amount_c < value) && (value < r2_bits_f32((u32) self->u32_24)))
  {
    amount_b = self->float_20;
    amount = 1.0f;
    if (amount_b < value)
    {
      amount = gt_fpu_add(gt_fpu_mul(gt_fpu_sub(value, amount_b), gt_fpu_div(-1.0f, gt_fpu_sub(r2_bits_f32((u32) self->u32_24), amount_b))), 1.0f);
    }
    else
      if (value < r2_bits_f32((u32) self->u32_1c))
    {
      amount = gt_fpu_add(r2_bits_f32((u32) self->u32_18), gt_fpu_mul(gt_fpu_sub(value, amount_c), gt_fpu_div(gt_fpu_sub(1.0f, r2_bits_f32((u32) self->u32_18)), gt_fpu_sub(r2_bits_f32((u32) self->u32_1c), amount_c))));
    }
  }
  return amount;
}

