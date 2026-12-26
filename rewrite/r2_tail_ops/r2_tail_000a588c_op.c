/* GT PSP EBOOT 0x000a588c - adapted tail operation */
#include "r2_tail_ops.h"
float r2_tail_000a588c_op(R2TailObjB *self)
{
  float amount;
  float amount_b;
  amount = 0.0f;
  if (GT_LOAD_P(R2TailObjB, self->ptr_8) != 0)
  {
    amount = (float) r2_ext_00151cc8(0.0f, gt_ptr_from_u32(GT_LOAD_P(R2TailObjB, self->ptr_8)->u32_c), self->u32_4);
    amount_b = (float) r2_ext_00151cc8(1.0f, gt_ptr_from_u32(GT_LOAD_P(R2TailObjB, self->ptr_8)->u32_c), self->u32_4);
    amount = gt_fpu_mul(gt_fpu_sub(amount_b, amount), 60.0f);
  }
  return amount;
}

