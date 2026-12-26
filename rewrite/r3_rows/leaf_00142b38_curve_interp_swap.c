/* GT PSP EBOOT 0x00142B38 - descending piecewise-linear lookup with swapped key/value tables. */
#include "r3_rows.h"

float leaf_00142b38_curve_interp_swap(const R3CurveHeaderSwap *curve, float x)
{
  s32 index = ((s32) curve->count_00) - 1;
  const float *values = GT_LOAD_P(const float, curve->values_04);
  const float *keys = GT_LOAD_P(const float, curve->keys_08);
  if ((x <= keys[index]) || (index <= 0))
    return values[index];
  for (;;)
  {
    float current = values[index];
    float below;
    if (current <= 0.0f)
      return 0.0f;
    below = keys[index - 1];
    if (!(below < x))
    {
      float t = gt_fpu_div(gt_fpu_sub(x, keys[index]), gt_fpu_sub(below, keys[index]));
      return gt_fpu_add(gt_fpu_mul(t, values[index - 1]), gt_fpu_mul(current, gt_fpu_sub(1.0f, t)));
    }
    --index;
    if (index == 0)
      return values[0];
  }

}

