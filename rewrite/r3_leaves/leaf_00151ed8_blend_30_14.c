/* GT PSP EBOOT 0x00151ED8 - blend chassis +0x30 toward its +0x14 value by progress x. */
#include "r3_leaves.h"

float leaf_00151ed8_blend_30_14(float x, const R3CarHolder *self)
{
  float t = gt_fpu_add(r3_fn_001519c4(self), x);
  const R3ChassisValues *values;
  (void) r3_fn_001511b0(self);
  values = r3_fn_001511b0(self);
  return gt_fpu_add(r3_mul(t, values->value_30), r3_mul(values->value_14, gt_fpu_sub(1.0f, t)));
}

