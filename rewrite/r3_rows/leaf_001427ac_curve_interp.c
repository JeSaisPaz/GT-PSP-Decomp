/* GT PSP EBOOT 0x001427AC - piecewise-linear lookup on a key/value float curve. */
#include "r3_rows.h"

float leaf_001427ac_curve_interp(const R3CurveHeader *curve, float x)
{
  u32 last = (u32) (((s32) curve->count_00) - 1);
  const float *keys = GT_LOAD_P(const float, curve->keys_04);
  const float *values = GT_LOAD_P(const float, curve->values_08);
  u32 index;
  float low_key;
  float low;
  float high;
  if (x <= keys[0])
    return values[0];
  if (keys[(s32) last] <= x)
    return values[(s32) last];
  index = 1u;
  if ((last >= 2u) && (!(x < keys[1])))
  {
    for (index = 2u; index != last; ++index)
    {
      if (x < keys[index])
        break;
    }

  }
  low_key = keys[(s32) (index - 1u)];
  low = values[(s32) (index - 1u)];
  high = values[index];
  return gt_fpu_add(low, gt_fpu_div(gt_fpu_mul(gt_fpu_sub(x, low_key), gt_fpu_sub(high, low)), gt_fpu_sub(keys[index], low_key)));
}

