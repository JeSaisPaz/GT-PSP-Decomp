/* GT PSP EBOOT 0x00152098 - blend chassis +0x20 toward its +0x04 value by progress x. */
#include "r3_leaves.h"

float leaf_00152098_blend_20_04(float x, const R3CarHolder *self)
{
  float t = gt_fpu_add(r3_fn_001519c4(self), x);
  const R3ChassisValues *values;
  (void) r3_fn_001511b0(self);
  values = r3_fn_001511b0(self);
  return gt_fpu_add(r3_mul(t, values->value_20), r3_mul(values->value_04, gt_fpu_sub(1.0f, t)));
}

