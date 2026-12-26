/* GT PSP EBOOT 0x0015ADD8 - three-angle conversion writing two float words. */
#include "r3_batch.h"

void batch_0015add8_convert_three_floats(float x, float y, float z, float *out0, float *out1)
{
  const float two_pi = r3b_bitsf(0x40C90FDBu);
  float fz = gt_fpu_mul(z, two_pi);
  float fy = gt_fpu_mul(y, y);
  float fx = gt_fpu_mul(fz, x);
  fz = gt_fpu_mul(fz, fx);
  fy = gt_fpu_div(fz, fy);
  *out1 = fz;
  *out0 = fy;
}

