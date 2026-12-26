/* GT PSP EBOOT 0x00145B9C - angle phase term returned in f0 with the sign in *sign_out. */
#include "r3_batch.h"

float batch_00145b9c_angle_phase(float x, float *sign_out)
{
  const float pi = r3b_bitsf(0x40490FDBu);
  const float half_pi = r3b_bitsf(0x3FC90FDBu);
  const float neg_half_pi = r3b_bitsf(0xBFC90FDBu);
  int below = x < neg_half_pi;
  float result = pi;
  float sign = 1.0f;
  result = gt_fpu_add(x, pi);
  if (!below)
  {
    result = 0.0f;
    sign = -1.0f;
    below = x < 0.0f;
    result = r3b_neg(x);
    if (!below)
    {
      result = half_pi;
      below = x < half_pi;
      sign = 1.0f;
      result = x;
      if (!below)
      {
        result = gt_fpu_sub(pi, x);
        sign = -1.0f;
      }
    }
  }
  *sign_out = sign;
  return result;
}

