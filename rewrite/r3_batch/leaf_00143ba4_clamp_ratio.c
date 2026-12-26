/* GT PSP EBOOT 0x00143BA4 - normalise the car value at +0x778 between global bottom and top to 0..1. */
#include "r3_batch.h"

float leaf_00143ba4_clamp_ratio(R3CarHolder *self)
{
  float value = r3_fn_00143b98(self);
  float top = r3_hot_data_004eeebc;
  float result = 1.0f;
  if (!(top <= value))
  {
    float bottom = r3_hot_data_004eeeb8;
    result = 0.0f;
    if (!(value <= bottom))
      result = gt_fpu_div(gt_fpu_sub(value, bottom), gt_fpu_sub(top, bottom));
  }
  return result;
}

