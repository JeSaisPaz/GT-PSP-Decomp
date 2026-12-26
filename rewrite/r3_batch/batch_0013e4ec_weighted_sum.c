/* GT PSP EBOOT 0x0013E4EC - weighted sum over a byte count with x13/x12 blend. */
#include "r3_batch.h"

float batch_0013e4ec_weighted_sum(float x12, float x13, R3CarSpec *spec, const float *a, const float *b, const float *c)
{
  u32 count = spec->weight_count_149D;
  float sum = 0.0f;
  float result;
  if (((s32) count) > 0)
  {
    u32 i = 0u;
    do
    {
      float va = a[i];
      float vb = b[i];
      float vc = c[i];
      float t = gt_fpu_add(gt_fpu_mul(va, va), gt_fpu_mul(vb, vb));
      ++i;
      sum = gt_fpu_add(sum, gt_fpu_mul(vc, t));
    }
    while (count != i);
  }
  result = gt_fpu_sub(x13, sum);
  result = gt_fpu_mul(result, x12);
  return gt_fpu_add(result, sum);
}

