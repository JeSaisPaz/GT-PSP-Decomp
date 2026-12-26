/* GT PSP EBOOT 0x0013880C - blend a component of the wheel state with the car's +0x10/+0x34 terms. */
#include "r3_rows.h"

float leaf_0013880c_wheel_blend(float x, R3CarHolder *self, u32 wheel_index, u32 component)
{
  const float *car_values = &GT_LOAD_P(R3CarPhysics, self->car)->value_10;
  const float *car_rates = &GT_LOAD_P(R3CarPhysics, self->car)->values_34[0];
  const R3WheelState *wheel = r3_fn_00151300(self, wheel_index);
  const float *wheel_values = &wheel->value_00;
  float sum = gt_fpu_add(car_values[component], wheel_values[component]);
  return gt_fpu_add(sum, gt_fpu_mul(car_rates[component], x));
}

