/* GT PSP EBOOT 0x0013C1AC - two-float eased blend. */
#include "r3_batch.h"

float batch_0013c1ac_blend_two_floats(float x, float y)
{
  const float span = r3b_bitsf(0x40855556u);
  float d = gt_fpu_div(gt_fpu_sub(span, y), span);
  float part = 0.0f;
  float result;
  if (!(d < 0.0f))
    part = gt_fpu_mul(d, r3b_bitsf(0x3E99999Au));
  result = gt_fpu_mul(gt_fpu_sub(1.0f, part), x);
  return gt_fpu_add(part, result);
}

