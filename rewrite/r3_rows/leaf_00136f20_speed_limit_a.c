/* GT PSP EBOOT 0x00136F20 - speed-dependent grip limit and first lookup value from the table. */
#include "r3_rows.h"

float leaf_00136f20_speed_limit_a(R3CarHolder *self, u16 *out)
{
  u32 pick = r3_fn_00142708(self, out);
  const R3GripRow *row = &r3_rows_table_004ee990[pick];
  R3CarPhysics *state = GT_LOAD_P(R3CarPhysics, self->car);
  float scale = GT_LOAD_P(R3CarSpec, self->spec)->value_13FC;
  float speed = state->value_6C4;
  float weighted = gt_fpu_mul(gt_fpu_mul(row->f_00, scale), speed);
  float damping = gt_fpu_mul(row->f_18, state->value_67C);
  float limit = gt_fpu_mul(gt_fpu_mul(speed, weighted), gt_fpu_sub(1.0f, damping));
  float low_key;
  float value;
  u32 converted;
  if (speed < 0.0f)
    speed = r3b_neg(speed);
  low_key = row->f_04;
  if (speed < low_key)
  {
    value = row->f_0C;
  }
  else
    if (row->f_08 < speed)
  {
    value = row->f_10;
  }
  else
  {
    float low = row->f_0C;
    float high = row->f_10;
    value = gt_fpu_add(low, gt_fpu_div(gt_fpu_mul(gt_fpu_sub(speed, low_key), gt_fpu_sub(high, low)), gt_fpu_sub(row->f_08, low_key)));
  }
  converted = (u32) r3b_trunc(value);
  if (2147483648.0f <= value)
    converted = ((u32) r3b_trunc(gt_fpu_sub(value, 2147483648.0f))) | 0x80000000u;
  out[0] = (u16) converted;
  if (row->f_14 < limit)
    limit = row->f_14;
  return limit;
}

