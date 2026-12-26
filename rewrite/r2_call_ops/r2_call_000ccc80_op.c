/* GT PSP EBOOT 0x000ccc80 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_000ccc80_op(float value, u32 value_b, u32 value_c)
{
  s32 value_d;
  (void) value_b;
  value_d = r2_ext_000ce01c(gt_ptr_from_u32(value_c));
  return value_d + gt_fpu_trunc_w(gt_fpu_mul(gt_fpu_div(value, 60.0f), 1000.0f));
}

