/* GT PSP EBOOT 0x00137CDC - compute a wheel's speed factor and interpolated level value. */
#include "r3_rows.h"

float leaf_00137cdc_wheel_speed_factor(const R3WheelState *object, float *out1, float *out2)
{
  const R3LevelScales *table = &r3_rows_scales_004eea14;
  float level = gt_fpu_mul(object->value_54, r3b_bitsf(0x39D5FEBFu));
  float low = gt_fpu_sub(level, r3b_bitsf(0x3E800000u));
  float floor_value = r3b_bitsf(0x3E4CCCCDu);
  float speed = object->value_34;
  float factor;
  float product;
  float begin;
  float result;
  if (low < floor_value)
    low = floor_value;
  else
    if (1.0f < low)
    low = 1.0f;
  if (speed < 0.0f)
    speed = r3b_neg(speed);
  factor = gt_fpu_sub(speed, r3b_bitsf(0x3FB1C71Du));
  factor = gt_fpu_mul(factor, r3b_bitsf(0x3E1374BCu));
  if (factor < 0.0f)
    factor = 0.0f;
  else
    if (1.0f < factor)
    factor = 1.0f;
  product = gt_fpu_mul(low, factor);
  product = gt_fpu_mul(product, table->base_00);
  out1[0] = product;
  begin = table->begin_04;
  if (speed <= begin)
  {
    result = table->low_08;
  }
  else
  {
    float end = table->high_0C;
    if (end <= speed)
    {
      result = table->top_10;
    }
    else
    {
      float from = table->low_08;
      float to = table->top_10;
      float offset = gt_fpu_mul(gt_fpu_sub(speed, begin), gt_fpu_sub(to, from));
      offset = gt_fpu_div(offset, gt_fpu_sub(end, begin));
      result = gt_fpu_add(from, offset);
    }
  }
  out2[0] = result;
  return result;
}

