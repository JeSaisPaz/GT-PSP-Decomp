/* GT PSP EBOOT 0x001519D0 - blend chassis +0x108 toward its +0x18 value by progress x. */
#include "r3_leaves.h"

float leaf_001519d0_blend_108_18(float x, const R3CarHolder *self)
{
  float t = gt_fpu_add(r3_fn_001519c4(self), x);
  const R3ChassisValues *values;
  (void) r3_fn_001511b0(self);
  values = r3_fn_001511b0(self);
  return gt_fpu_add(r3_mul(t, values->value_108), r3_mul(values->value_18, gt_fpu_sub(1.0f, t)));
}

