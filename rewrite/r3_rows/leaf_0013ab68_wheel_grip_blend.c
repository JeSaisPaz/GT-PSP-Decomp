/* GT PSP EBOOT 0x0013AB68 - blend the wheel load and speed values for a gear pair. */
#include "r3_rows.h"

float leaf_0013ab68_wheel_grip_blend(const R3CarHolder *self, float *out)
{
  const R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
  R3WheelState *first;
  R3WheelState *second;
  u32 side;
  u32 pair;
  float sum;
  float half;
  float total;
  float blend;
  float result;
  if ((car->field_538 == 0.0f) || (car->value_5EC == 0.0f))
  {
    out[0] = 1.0f;
    return 0.0f;
  }
  side = ((u32) GT_LOAD_P(R3CarSpec, self->spec)->gear_profile.kind_02) << 1;
  pair = side ^ 1u;
  first = r3_fn_00151300(self, side);
  second = r3_fn_00151300(self, pair);
  sum = gt_fpu_add(first->value_34, second->value_34);
  half = gt_fpu_mul(sum, 0.5f);
  if (half < 0.0f)
    half = r3b_neg(half);
  first = r3_fn_00151300(self, side);
  second = r3_fn_00151300(self, pair);
  total = gt_fpu_add(first->value_84, second->value_84);
  blend = gt_fpu_add(gt_fpu_mul(half, 0.011999999f), 0.3f);
  result = gt_fpu_mul(total, 0.2f);
  out[0] = blend;
  return result;
}

