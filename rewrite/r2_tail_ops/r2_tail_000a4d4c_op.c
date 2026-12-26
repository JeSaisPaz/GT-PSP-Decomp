/* GT PSP EBOOT 0x000a4d4c - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000a4d4c_op(R2TailObjA *self, R2TailObjA *other, R2TailObjA *third)
{
  float amount;
  float amount_b;
  if (((s32) self->u32_c) != 0)
  {
    amount = r2_ext_001512dc((s32) self->u32_c);
    third->u32_0 = r2_f32_bits(gt_fpu_mul((float) amount, 0.5f));
    amount = r2_ext_001512e8(self->u32_c);
    third->u32_4 = r2_f32_bits((float) amount);
    amount_b = (float) r2_ext_001512c8(self->u32_c);
    amount = r2_bits_f32((u32) third->u32_0);
    third->u32_8 = r2_f32_bits((float) amount_b);
    other->u32_4 = r2_f32_bits((float) 0.0f);
    other->u32_0 = r2_f32_bits((float) gt_fpu_neg(amount));
    amount = (float) r2_ext_001512b4(self->u32_c);
    other->u32_8 = r2_f32_bits((float) gt_fpu_neg(amount));
  }
  return;
}

