/* GT PSP EBOOT 0x00140768 - scale a value by the surface grip table, or return the replacement entry. */
#include "r3_rows.h"

float leaf_00140768_grip_scale(float x, R3CarHolder *self, u32 braking)
{
  const R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
  u32 kind;
  s32 step;
  if (car->mode_03 == 2)
    return x;
  if (car->byte_0E != 0u)
    return x;
  kind = (braking != 0u) ? (6u) : (5u);
  if (((s32) (u32) r3_fn_001405d8(self, (s32) kind)) <= 0)
    return x;
  step = (s32) r3_fn_001404f8(self, (s32) kind, 0, 0);
  if (step < 0)
    step = 0;
  else
    if (step > 10)
    step = 10;
  if ((r3_rows_data_004eeb28 == 0u) && (r3_fn_00140588(self) != 0u))
  {
    if (braking == 0u)
      return r3_rows_table_004eebbc[step];
    return r3_rows_table_004eeb8c[step];
  }
  if (braking == 0u)
    return gt_fpu_mul(x, r3_rows_table_004eeb5c[step]);
  return gt_fpu_mul(x, r3_rows_table_004eeb2c[step]);
}

