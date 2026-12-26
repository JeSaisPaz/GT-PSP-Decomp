/* GT PSP EBOOT 0x0015201C - blend chassis +0x24 toward its +0x08 value by progress x. */
#include "r3_leaves.h"

float leaf_0015201c_blend_24_08(float x, const R3CarHolder *self)
{
  float t = gt_fpu_add(r3_fn_001519c4(self), x);
  const R3ChassisValues *values;
  (void) r3_fn_001511b0(self);
  values = r3_fn_001511b0(self);
  return gt_fpu_add(r3_mul(t, values->value_24), r3_mul(values->value_08, gt_fpu_sub(1.0f, t)));
}

