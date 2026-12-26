/* GT PSP EBOOT 0x00151A3C - indexed blend from chassis +0xf8 toward wheel state +0xf8, halved into 0.5..1. */
#include "r3_leaves.h"

float leaf_00151a3c_blend_f8_indexed(float x, const R3CarHolder *self, u32 index)
{
  float u = gt_fpu_add(r3_fn_001519c4(self), x);
  const R3ChassisValues *values = r3_fn_001511b0(self);
  const R3WheelState *wheel = r3_fn_00151300(self, index);
  float far = values->far_F8[index];
  float near = wheel->value_F8;
  float blend = gt_fpu_add(r3_mul(u, far), r3_mul(near, gt_fpu_sub(1.0f, u)));
  return gt_fpu_add(r3_mul(blend, 0.5f), 0.5f);
}

