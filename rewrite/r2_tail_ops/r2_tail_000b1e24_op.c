/* GT PSP EBOOT 0x000b1e24 - adapted tail operation */
#include "r2_tail_ops.h"
s32 r2_tail_000b1e24_op(R2TailObjD *self)
{
  float amount;
  amount = (float) r2_ext_00346430(-r2_bits_f32((u32) self->u32_0), -r2_bits_f32((u32) self->u32_4));
  return (s32) ((s16) gt_fpu_trunc_w(gt_fpu_mul(amount, 10430.378f)));
}

