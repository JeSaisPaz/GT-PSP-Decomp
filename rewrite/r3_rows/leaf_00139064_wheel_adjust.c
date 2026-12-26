/* GT PSP EBOOT 0x00139064 - adjust one wheel-pair value by a sine-scaled term. */
#include "r3_rows.h"

float leaf_00139064_wheel_adjust(R3CarSpec *base, u32 selector, float unused, float input)
{
  s32 pair = ((s32) selector) >> 1;
  const float *first_ptr = (&base->values_1384[0]) + pair;
  const float *second_ptr = (&base->values_20[2]) + pair;
  float first = first_ptr[0];
  float second = second_ptr[0];
  (void) unused;
  if (first != 0.0f)
  {
    float angle = r3_fn_00346430(input, first);
    float sine = r3_fn_003459b8(angle);
    second = gt_fpu_sub(second, gt_fpu_mul(first, gt_fpu_sub(1.0f, sine)));
  }
  if ((selector & 1u) == 0u)
    second = r3b_neg(second);
  return second;
}

