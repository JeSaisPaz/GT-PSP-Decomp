/* GT PSP EBOOT 0x000c0b30 - adapted tail operation */
#include "r2_tail_ops.h"
float r2_tail_000c0b30_op(u32 value, u32 value_b)
{
  float amount;
  (void) value;
  amount = (float) r2_ext_000c0ae0(gt_ptr_from_u32(value));
  return gt_fpu_add(gt_fpu_mul(gt_fpu_mul(gt_fpu_sub(1.0f, amount), (float) value_b), -0.01f), 1.0f);
}

