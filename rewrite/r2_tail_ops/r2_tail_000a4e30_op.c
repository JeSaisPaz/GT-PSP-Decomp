/* GT PSP EBOOT 0x000a4e30 - adapted tail operation */
#include "r2_tail_ops.h"
float r2_tail_000a4e30_op(R2TailObjA *self)
{
  s32 value;
  float amount;
  amount = 0.0f;
  if ((((u8) self->s8_18) != '\0') && (((s32) self->u32_c) != 0))
  {
    amount = self->float_30;
    value = r2_ext_00152530((s32) self->u32_c);
    if (value == 0)
    {
      return amount;
    }
    amount = gt_fpu_mul(amount, 0.5f);
  }
  return amount;
}

