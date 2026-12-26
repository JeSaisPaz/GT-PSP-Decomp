/* GT PSP EBOOT 0x000a55c8 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000a55c8_op(R2TailObjB *self, R2TailObjA *other)
{
  float amount;
  float amount_b;
  if (GT_LOAD_P(R2TailObjB, self->ptr_8) != 0)
  {
    amount = (float) r2_ext_00151cc8(0.0f, gt_ptr_from_u32(GT_LOAD_P(R2TailObjB, self->ptr_8)->u32_c), self->u32_4);
    amount_b = (float) r2_ext_00151cc8(1.0f, gt_ptr_from_u32(GT_LOAD_P(R2TailObjB, self->ptr_8)->u32_c), self->u32_4);
    other->u32_8 = r2_f32_bits((float) 0.0f);
    other->u32_4 = r2_f32_bits((float) 0.0f);
    other->u32_0 = r2_f32_bits(gt_fpu_mul((float) gt_fpu_sub(amount_b, amount), 60.0f));
  }
  return;
}

