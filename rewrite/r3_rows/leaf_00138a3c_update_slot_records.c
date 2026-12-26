/* GT PSP EBOOT 0x00138A3C - update the four wheel slot correction records. */
#include "r3_rows.h"

u32 leaf_00138a3c_update_slot_records(R3CarHolder *self)
{
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
  R3CarSpec *spec = GT_LOAD_P(R3CarSpec, self->spec);
  u32 flag = r3_fn_001517bc(self);
  u32 index;
  for (index = 0u; index != 4u; ++index)
  {
    u32 pair = index >> 1;
    if (flag != 0u)
    {
      R3WheelState *wheel = r3_fn_00151300(self, index);
      wheel->value_C8 = r3b_bitsf(0x40400000u);
      continue;
    }
    {
      R3WheelState *wheel = r3_fn_00151300(self, index);
      float measured = r3_fn_0013891c(self, index);
      float sum = gt_fpu_add(wheel->value_BC, wheel->value_C4);
      float adjusted = r3_fn_0013880c(measured, self, index, 2u);
      float scale = spec->values_318[pair];
      float curve = r3_fn_003459b8(car->value_700);
      float rate = car->values_64[2];
      float limit = car->values_34[2];
      float scaled_curve = gt_fpu_mul(scale, curve);
      float rate_zero = gt_fpu_mul(rate, 0.0f);
      float divisor = wheel->value_D0;
      float scaled_limit = gt_fpu_mul(scale, limit);
      float again;
      float table_value;
      float target;
      sum = gt_fpu_add(sum, rate_zero);
      again = spec->values_318[pair];
      sum = gt_fpu_add(sum, scaled_curve);
      table_value = spec->rows_36C[pair].value_00;
      sum = gt_fpu_sub(sum, scaled_limit);
      target = gt_fpu_sub(adjusted, sum);
      target = gt_fpu_mul(target, rate);
      target = gt_fpu_div(target, divisor);
      target = gt_fpu_sub(target, again);
      target = gt_fpu_add(target, table_value);
      target = gt_fpu_sub(target, measured);
      wheel->value_C8 = target;
    }
  }

  return 4u;
}

