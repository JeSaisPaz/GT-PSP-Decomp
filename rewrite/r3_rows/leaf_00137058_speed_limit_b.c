/* GT PSP EBOOT 0x00137058 - second speed-dependent grip limit and float lookup value. */
#include "r3_rows.h"

float leaf_00137058_speed_limit_b(R3CarHolder *self, float *out)
{
  u32 pick = r3_fn_00142708(self, out);
  const R3GripRow *row = &r3_rows_table_004ee990[pick];
  R3CarPhysics *state = GT_LOAD_P(R3CarPhysics, self->car);
  float scale = GT_LOAD_P(R3CarSpec, self->spec)->value_13FC;
  float speed = state->value_6C4;
  float weighted = gt_fpu_mul(gt_fpu_mul(row->f_1C, scale), speed);
  float damping = gt_fpu_mul(row->f_18, state->value_680);
  float limit = gt_fpu_mul(gt_fpu_mul(speed, weighted), gt_fpu_sub(1.0f, damping));
  float low_key;
  float value;
  if (speed < 0.0f)
    speed = r3b_neg(speed);
  low_key = row->f_20;
  if (speed < low_key)
  {
    value = row->f_28;
  }
  else
    if (row->f_24 < speed)
  {
    value = row->f_2C;
  }
  else
  {
    float low = row->f_28;
    float high = row->f_2C;
    value = gt_fpu_add(low, gt_fpu_div(gt_fpu_mul(gt_fpu_sub(speed, low_key), gt_fpu_sub(high, low)), gt_fpu_sub(row->f_24, low_key)));
  }
  out[0] = value;
  if (row->f_30 < limit)
    limit = row->f_30;
  return limit;
}

