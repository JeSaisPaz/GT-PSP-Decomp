/* GT PSP EBOOT 0x000f9cf4 - call leaf operation */
#include "r2_call_ops.h"
float r2_call_000f9cf4_op(u32 value, u32 value_b)
{
  float amount;
  float amount_b;
  amount = r2_ext_000f9b9c(gt_ptr_from_u32(value), value_b);
  amount_b = r2_ext_000f9c78(gt_ptr_from_u32(value), value_b);
  return gt_fpu_sub(amount, amount_b);
}

