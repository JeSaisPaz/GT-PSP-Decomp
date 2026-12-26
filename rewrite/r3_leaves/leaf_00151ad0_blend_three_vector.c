/* GT PSP EBOOT 0x00151AD0 - blend three vector components from chassis +0xc8 and wheel config/state. */
#include "r3_leaves.h"

const void *leaf_00151ad0_blend_three_vector(float x, R3CarHolder *self, float *out, u32 index)
{
  float t = gt_fpu_add(r3_fn_001519c4(self), x);
  const R3ChassisValues *values = r3_fn_001511b0(self);
  const R3WheelConfig *config = r3_fn_00138780(self, index);
  const R3WheelState *wheel = r3_fn_00151300(self, index);
  const R3TripleFloat *blend = &values->vectors_C8[index];
  float inverse = gt_fpu_sub(1.0f, t);
  out[0] = gt_fpu_add(r3_mul(t, blend->x_00), r3_mul(inverse, config->value_00));
  out[1] = gt_fpu_add(r3_mul(t, blend->y_04), r3_mul(inverse, wheel->value_BC));
  out[2] = gt_fpu_add(r3_mul(t, blend->z_08), r3_mul(inverse, config->value_08));
  return wheel;
}

