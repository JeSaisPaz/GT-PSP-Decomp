/* GT PSP EBOOT 0x00154410 - interpolate the per-tyre table value for the current kind. */
#include "r3_rows.h"

float leaf_00154410_wheel_interp(R3CarHolder *self, s32 index)
{
  R3CarSpec *spec = GT_LOAD_P(R3CarSpec, self->spec);
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
  const R3GearTableRow *row = &r3_rows_table_004ef440[spec->byte_140E];
  u32 kind = row->flag_00;
  if (kind == 2u)
  {
    float speed = car->value_6C4;
    if (speed >= row->value_14)
      return row->value_0C;
    if (row->value_10 < speed)
      return gt_fpu_div(gt_fpu_mul(row->value_0C, gt_fpu_sub(speed, row->value_10)), gt_fpu_sub(row->value_14, row->value_10));
    return 0.0f;
  }
  if (kind == 4u)
    return r3_fn_00150f18(self, (u32) (index >> 1));
  if (kind == 3u)
  {
    R3WheelState *wheel = r3_fn_00151300(self, (u32) index);
    if (r3_rows_data_004da0e8[wheel->kind_E9] == 0u)
      return row->value_0C;
    return 0.0f;
  }
  return 0.0f;
}

