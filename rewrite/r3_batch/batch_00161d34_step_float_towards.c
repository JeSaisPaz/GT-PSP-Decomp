/* GT PSP EBOOT 0x00161D34 - step a float *value toward x by y; snap when within +-1. */
#include "r3_batch.h"

u32 batch_00161d34_step_float_towards(float x, float y, float *value)
{
  float current = *value;
  float delta = gt_fpu_sub(x, current);
  float step = gt_fpu_mul(delta, y);
  if (((-1.0f) < delta) && (delta < 1.0f))
  {
    *value = x;
    return 1u;
  }
  *value = gt_fpu_add(current, step);
  return 0u;
}

