/* GT PSP EBOOT 0x0013860C - difference of two wrapped angles, wrapped into [-pi, pi). */
#include "r3_leaves.h"

float leaf_0013860c_angle_difference(const float *a, const float *b)
{
  const float pi = r3_bits_f32(0x40490FDBu);
  const float two_pi = r3_bits_f32(0x40C90FDBu);
  float angle_a = r3_fn_0013854c(a);
  float angle_b = r3_fn_0013854c(b);
  float difference = gt_fpu_sub(angle_a, angle_b);
  if (pi <= difference)
    difference = gt_fpu_sub(difference, two_pi);
  else
    if (difference < gt_fpu_neg(pi))
    difference = gt_fpu_add(difference, two_pi);
  return difference;
}

