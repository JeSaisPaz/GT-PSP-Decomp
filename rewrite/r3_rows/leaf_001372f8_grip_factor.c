/* GT PSP EBOOT 0x001372F8 - select the grip strategy and return its factor. */
#include "r3_rows.h"

float leaf_001372f8_grip_factor(R3CarHolder *self, float *out)
{
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
  R3CarSpec *setup;
  const R3GripRow *row;
  float speed;
  float limit;
  u32 gear;
  float ratio;
  float low;
  float factor;
  float load;
  if (r3_fn_00144170(self) != 0u)
    return r3_fn_00143918(self, out);
  if (r3_fn_0013ab40(&GT_LOAD_P(R3CarSpec, self->spec)->gear_profile) != 0u)
    return r3_fn_0013ab68(self, out);
  setup = GT_LOAD_P(R3CarSpec, self->spec);
  if ((setup->byte_146D == 0u) || (car->coasting_5F9 == 0u))
  {
    out[0] = 1.0f;
    return 0.0f;
  }
  row = &r3_rows_table_004ee990[1];
  speed = car->value_5F4;
  limit = row->f_28;
  if (speed < 0.0f)
    speed = r3b_neg(speed);
  if (limit < speed)
    speed = limit;
  gear = car->gear_5F8;
  ratio = gt_fpu_div(gt_fpu_mul(speed, setup->values_2C8[gear]), gt_fpu_mul(limit, setup->values_2C8[1]));
  if (ratio < 0.0f)
    ratio = r3b_neg(ratio);
  low = row->f_20;
  factor = gt_fpu_add(low, gt_fpu_mul(ratio, gt_fpu_sub(row->f_24, low)));
  load = r3_fn_00145d40(self);
  if (load < 0.0f)
    load = r3b_neg(load);
  out[0] = gt_fpu_add(row->f_30, gt_fpu_mul(load, row->f_2C));
  return factor;
}

