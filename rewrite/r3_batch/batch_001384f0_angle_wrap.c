/* GT PSP EBOOT 0x001384F0 - wrap an angle into the -pi..pi range. */
#include "r3_batch.h"

float batch_001384f0_angle_wrap(float *angle)
{
  const float pi = r3b_bitsf(0x40490FDBu);
  const float two_pi = r3b_bitsf(0x40C90FDBu);
  const float neg_two_pi = r3b_bitsf(0xC0C90FDBu);
  float value = *angle;
  float abs_value = r3b_bitsf(r3b_fbits(value) & 0x7FFFFFFFu);
  float turns = gt_fpu_div(gt_fpu_add(abs_value, pi), two_pi);
  float whole = gt_fpu_cvt_s_w((s32) r3b_trunc(turns));
  float offset = neg_two_pi;
  if (value < 0.0f)
    offset = two_pi;
  return gt_fpu_add(value, gt_fpu_mul(offset, whole));
}


