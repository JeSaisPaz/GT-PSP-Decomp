/* GT PSP EBOOT 0x00152268 - blend chassis +0x38 toward car physics +0x700 by progress x. */
#include "r3_leaves.h"

float leaf_00152268_blend_38_owner_700(float x, const R3CarHolder *self)
{
  float t = gt_fpu_add(r3_fn_001519c4(self), x);
  const R3ChassisValues *values = r3_fn_001511b0(self);
  float far = values->value_38;
  float near = GT_LOAD_P(R3CarPhysics, self->car)->value_700;
  return gt_fpu_add(r3_mul(t, far), r3_mul(near, gt_fpu_sub(1.0f, t)));
}

