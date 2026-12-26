/* GT PSP EBOOT 0x0014E550 - x * 3.8125 clamped to -1..1. */
#include "r3_batch.h"

float batch_0014e550_scale_clamp(float x)
{
  float r = gt_fpu_mul(x, r3b_bitsf(0x40747645u));
  if (1.0f < r)
    return 1.0f;
  if (r < (-1.0f))
    return -1.0f;
  return r;
}

