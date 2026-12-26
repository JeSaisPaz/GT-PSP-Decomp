/* GT PSP EBOOT 0x00151F44 - blend chassis +0x2c toward its +0x10 value by progress x. */
#include "r3_leaves.h"

float leaf_00151f44_blend_2c_10(float x, const R3CarHolder *self)
{
  float t = gt_fpu_add(r3_fn_001519c4(self), x);
  const R3ChassisValues *values;
  (void) r3_fn_001511b0(self);
  values = r3_fn_001511b0(self);
  return gt_fpu_add(r3_mul(t, values->value_2C), r3_mul(values->value_10, gt_fpu_sub(1.0f, t)));
}

