/* GT PSP EBOOT 0x00143CF0 - ease one wheel's +0x534 value towards its target. */
#include "r3_rows.h"

float leaf_00143cf0_ease_towards(R3CarHolder *self)
{
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
  const float one = r3b_bitsf(0x3F800000u);
  float current = car->throttle_534;
  float count = gt_fpu_cvt_s_w((s32) car->half_58E);
  float fraction = r3_fn_00143aa0(self);
  float rate;
  float limit_a;
  float base;
  float limit;
  float offset;
  float extra;
  float target;
  float difference;
  float dt;
  float scaled;
  if (one <= fraction)
    return r3_fn_001451a0(self, current);
  rate = gt_fpu_mul(r3_rows_data_004eeef8, r3b_bitsf(0x46151B5Eu));
  limit_a = gt_fpu_div(rate, count);
  base = car->value_57C;
  limit = gt_fpu_mul(base, r3_rows_data_004eeefc);
  offset = gt_fpu_mul(gt_fpu_sub(r3_rows_data_004eef04, count), r3_rows_data_004eef00);
  if (limit_a < limit)
    limit = limit_a;
  extra = car->value_580;
  target = gt_fpu_add(offset, gt_fpu_div(gt_fpu_add(limit, extra), gt_fpu_add(base, extra)));
  if (target < 0.0f)
    target = 0.0f;
  if (current < target)
    current = target;
  if (one < current)
    current = one;
  car->throttle_534 = current;
  difference = gt_fpu_sub(r3_fn_001451a0(self, current), limit);
  dt = r3_fn_0015149c(self);
  scaled = gt_fpu_mul(gt_fpu_mul(limit, count), r3b_bitsf(0x38DBC304u));
  r3_fn_00143c74(self, gt_fpu_mul(dt, scaled));
  return difference;
}


