/* GT PSP EBOOT 0x00152338 - blend chassis +0x40 toward car physics +0x708 by progress x. */
#include "r3_leaves.h"

float leaf_00152338_blend_40_owner_708(float x, const R3CarHolder *self)
{
  float t = gt_fpu_add(r3_fn_001519c4(self), x);
  const R3ChassisValues *values = r3_fn_001511b0(self);
  float far = values->value_40;
  float near = GT_LOAD_P(R3CarPhysics, self->car)->value_708;
  return gt_fpu_add(r3_mul(t, far), r3_mul(near, gt_fpu_sub(1.0f, t)));
}

