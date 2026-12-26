/* GT PSP EBOOT 0x00151140 - squared blend between chassis value +0x98[index] and wheel value +0xAC. */
#include "r3_batch.h"

float leaf_00151140_blend_field_ac(R3CarHolder *self, u32 index, float t)
{
  R3ChassisValues *values = r3_fn_001511b0(self);
  float a = values->values_98[index];
  R3WheelState *entry = r3_fn_00151300(self, index);
  float b = entry->value_AC;
  float blend = gt_fpu_add(b, r3_mul(gt_fpu_sub(a, b), t));
  return r3_mul(blend, blend);
}

