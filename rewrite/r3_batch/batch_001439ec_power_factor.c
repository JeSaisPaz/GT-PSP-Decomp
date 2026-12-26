/* GT PSP EBOOT 0x001439EC - power factor 49.0 scaled down for counts >= 101, times x. */
#include "r3_batch.h"

float batch_001439ec_power_factor(float x, s32 count)
{
  float factor = 49.0f;
  if (count >= 101)
  {
    factor = gt_fpu_div(r3b_bitsf(0x47BA6236u), gt_fpu_cvt_s_w(count));
    if (49.0f < factor)
      factor = 49.0f;
  }
  return gt_fpu_mul(factor, x);
}


