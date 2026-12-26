/* GT PSP EBOOT 0x00151BC0 - indexed blend from chassis +0xb8 toward wheel config +0x14 by progress x. */
#include "r3_leaves.h"

float leaf_00151bc0_blend_b8_indexed(float x, const R3CarHolder *self, u32 index)
{
  float t = gt_fpu_add(r3_fn_001519c4(self), x);
  const R3ChassisValues *values = r3_fn_001511b0(self);
  const R3WheelConfig *config = r3_fn_00138780(self, index);
  float far = values->far_B8[index];
  float near = config->value_14;
  return gt_fpu_add(r3_mul(t, far), r3_mul(near, gt_fpu_sub(1.0f, t)));
}

