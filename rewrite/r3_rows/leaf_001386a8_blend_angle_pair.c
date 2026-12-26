/* GT PSP EBOOT 0x001386A8 - blend two weighted wrapped angles, bringing them within pi first. */
#include "r3_rows.h"

float leaf_001386a8_blend_angle_pair(const float *weight_a, const float *source,
                                     const float *weight_b, const float *second)
{
  const float pi = r3b_bitsf(0x40490FDBu);
  const float two_pi = r3b_bitsf(0x40C90FDBu);
  float angle_a = r3_fn_0013854c(source);
  float angle_b = r3_fn_0013854c(second);
  float diff = gt_fpu_sub(angle_a, angle_b);
  float sum;
  if (pi <= diff)
    angle_b = gt_fpu_add(angle_b, two_pi);
  else
    if (diff < gt_fpu_neg(pi))
    angle_a = gt_fpu_add(angle_a, two_pi);
  sum = gt_fpu_add(gt_fpu_mul(angle_a, *weight_a), gt_fpu_mul(angle_b, *weight_b));
  return r3_fn_0013854c(&sum);
}

