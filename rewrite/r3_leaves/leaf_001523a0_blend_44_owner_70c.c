/* GT PSP EBOOT 0x001523A0 - blend chassis +0x44 toward car physics +0x70c by progress x. */
#include "r3_leaves.h"

float leaf_001523a0_blend_44_owner_70c(float x, const R3CarHolder *self)
{
  float t = gt_fpu_add(r3_fn_001519c4(self), x);
  const R3ChassisValues *values = r3_fn_001511b0(self);
  float far = values->value_44;
  float near = GT_LOAD_P(R3CarPhysics, self->car)->value_70C;
  return gt_fpu_add(r3_mul(t, far), r3_mul(near, gt_fpu_sub(1.0f, t)));
}

