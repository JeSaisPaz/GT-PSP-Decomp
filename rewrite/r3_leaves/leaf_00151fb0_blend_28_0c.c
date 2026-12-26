/* GT PSP EBOOT 0x00151FB0 - blend chassis +0x28 toward its +0x0c value by progress x. */
#include "r3_leaves.h"

float leaf_00151fb0_blend_28_0c(float x, const R3CarHolder *self)
{
  float t = gt_fpu_add(r3_fn_001519c4(self), x);
  const R3ChassisValues *values;
  (void) r3_fn_001511b0(self);
  values = r3_fn_001511b0(self);
  return gt_fpu_add(r3_mul(t, values->value_28), r3_mul(values->value_0C, gt_fpu_sub(1.0f, t)));
}

