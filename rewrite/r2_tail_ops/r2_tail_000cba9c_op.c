/* GT PSP EBOOT 0x000cba9c - sample an angle field and return its absolute deviation */
#include "r2_tail_ops.h"
float r2_tail_000cba9c_op(float angle, float reference, GT_PTR32(R2TailCallContext) *context)
{
  float out_a[3];
  float out_b[3];
  u32 state = (GT_LOAD_P(R2TailCallContext, *context))->state_61c;
  float result;
  r2_ext_000cf90c(reference, 0.0f, state, out_a, out_b, 6);
  result = r2_ext_000cede0(gt_fpu_sub(angle, out_b[1]), state);
  if (result < 0.0f)
    result = gt_fpu_neg(result);
  return result;
}

