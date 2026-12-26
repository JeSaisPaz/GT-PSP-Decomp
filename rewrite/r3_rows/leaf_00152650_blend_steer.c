/* GT PSP EBOOT 0x00152650 - blend steer with chassis and wheel values. */
#include "r3_rows.h"

float leaf_00152650_blend_steer(R3CarHolder *self, u32 index, float x)
{
  float t = gt_fpu_add(r3_fn_001519c4(self), x);
  R3CarSpec *spec = GT_LOAD_P(R3CarSpec, self->spec);
  R3ChassisValues *chassis = r3_fn_001511b0(self);
  float chassis_value = chassis->values_48[index];
  R3WheelState *wheel = r3_fn_00151300(self, index);
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
  float blended;
  float steer;
  blended = gt_fpu_add(gt_fpu_mul(t, chassis_value), gt_fpu_mul(wheel->value_CC, gt_fpu_sub(1.0f, t)));
  steer = car->value_520;
  return r3_fn_0015cfd4(spec, index, steer, blended);
}

