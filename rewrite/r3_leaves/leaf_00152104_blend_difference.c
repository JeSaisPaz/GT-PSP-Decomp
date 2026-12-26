/* GT PSP EBOOT 0x00152104 - clamp blend_20_04 minus blend_2c_10 at 0. */
#include "r3_leaves.h"

float leaf_00152104_blend_difference(float x, const R3CarHolder *self)
{
  float t = gt_fpu_add(r3_fn_001519c4(self), x);
  float a = r3_fn_00152098(t, self);
  float b = r3_fn_00151f44(t, self);
  float d = gt_fpu_sub(a, b);
  if (d < 0.0f)
    d = 0.0f;
  return d;
}

