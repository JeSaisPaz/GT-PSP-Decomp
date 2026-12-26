/* GT PSP EBOOT 0x00151CC8 - indexed blend from chassis +0x88 toward wheel state +0x20 by progress x. */
#include "r3_leaves.h"

float leaf_00151cc8_blend_88_indexed(float x, const R3CarHolder *self, u32 index)
{
  float t = gt_fpu_add(r3_fn_001519c4(self), x);
  const R3ChassisValues *values = r3_fn_001511b0(self);
  const R3WheelState *wheel = r3_fn_00151300(self, index);
  float far = values->far_88[index];
  float near = wheel->value_20;
  return gt_fpu_add(r3_mul(t, far), r3_mul(near, gt_fpu_sub(1.0f, t)));
}

