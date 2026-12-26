/* GT PSP EBOOT 0x000d6db4 - adapted tail operation */
#include "r2_tail_ops.h"
s32 r2_tail_000d6db4_op(R2TailObjM *self)
{
  s32 value;
  float amount;
  value = -1;
  if (((s32) self->u32_40) != 0)
  {
    amount = fn_str_hbinaryreader_003621e8(gt_fpu_div(gt_fpu_cvt_s_w(((s32) self->u32_40) - ((s32) self->u32_38)), 59.94f));
    value = gt_fpu_trunc_w(amount);
  }
  return value;
}

