/* GT PSP EBOOT 0x000a5e48 - adapted tail operation */
#include "r2_tail_ops.h"
#include "../include/gt_fpu.h"
u64 r2_tail_000a5e48_op(R2TailObjB *self)
{
  s32 value;
  s32 value_b;
  float amount;
  float amount_b;
  float amount_c;
  amount_b = 1.0f;
  value = (s32) self->u32_c;
  amount = 1.0f;
  if (value != 0)
  {
    amount = 0.0f;
    amount_b = 0.0f;
    value_b = 0;
    while (1)
    {
      amount_c = (float) r2_ext_00151c44(0.0f, gt_ptr_from_u32(value), value_b);
      amount = gt_fpu_add(amount, amount_c);
      amount_c = (float) r2_ext_00151bc0(0.0f, gt_ptr_from_u32(self->u32_c), value_b);
      amount_b = gt_fpu_add(amount_b, amount_c);
      if ((value_b + 1) == 4)
        break;
      value = (s32) self->u32_c;
      value_b = value_b + 1;
    }

    amount = gt_fpu_mul(amount, 0.25f);
    amount_b = gt_fpu_mul(amount_b, 0.25f);
  }
  return r2_concat44(gt_fpu_bits(amount), gt_fpu_bits(amount_b));
}

