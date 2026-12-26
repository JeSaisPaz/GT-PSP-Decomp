/* GT PSP EBOOT 0x00152200 - blend chassis +0x34 toward car physics +0x6fc by progress x. */
#include "r3_leaves.h"

float leaf_00152200_blend_34_owner_6fc(float x, const R3CarHolder *self)
{
  float t = gt_fpu_add(r3_fn_001519c4(self), x);
  const R3ChassisValues *values = r3_fn_001511b0(self);
  float far = values->value_34;
  float near = GT_LOAD_P(R3CarPhysics, self->car)->value_6FC;
  return gt_fpu_add(r3_mul(t, far), r3_mul(near, gt_fpu_sub(1.0f, t)));
}

