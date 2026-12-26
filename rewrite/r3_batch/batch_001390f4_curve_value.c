/* GT PSP EBOOT 0x001390F4 - curve value with slope step and optional pair correction. */
#include "r3_batch.h"

float batch_001390f4_curve_value(float x, float y, R3CarSpec *self, s32 index)
{
  u32 base = (u32) (index >> 1);
  float origin = self->origin_136C[base];
  float step = gt_fpu_mul(self->step_1374[base], y);
  float value = gt_fpu_add(origin, step);
  if (index < 2)
  {
    float scale = self->value_1394;
    x = gt_fpu_mul(scale, x);
    if (scale != 0.0f)
    {
      int above = 0.0f <= x;
      float gain = (above == (index != 0)) ? (self->value_13C) : (self->value_138);
      float term = gt_fpu_mul(x, gain);
      value = gt_fpu_add(value, (index != 0) ? (r3b_neg(term)) : (term));
    }
  }
  return value;
}

