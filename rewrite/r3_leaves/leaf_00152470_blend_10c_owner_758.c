/* GT PSP EBOOT 0x00152470 - blend chassis +0x10c toward car physics +0x758 by progress x. */
#include "r3_leaves.h"

float leaf_00152470_blend_10c_owner_758(float x, const R3CarHolder *self)
{
  float t = gt_fpu_add(r3_fn_001519c4(self), x);
  const R3ChassisValues *values = r3_fn_001511b0(self);
  float far = values->value_10C;
  float near = GT_LOAD_P(R3CarPhysics, self->car)->steer_758;
  return gt_fpu_add(r3_mul(t, far), r3_mul(near, gt_fpu_sub(1.0f, t)));
}

