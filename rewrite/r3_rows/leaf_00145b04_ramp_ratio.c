/* GT PSP EBOOT 0x00145B04 - ramp table ratio for a 0/1 selector. */
#include "r3_rows.h"

float leaf_00145b04_ramp_ratio(u32 selector, float x)
{
  const R3RampTable *table = &r3_rows_table_004da508;
  float k;
  float m;
  float rest;
  if (table->enabled_102[selector] == 0u)
    return 1.0f;
  k = gt_fpu_mul((float) ((u32) table->floor_104[selector]), r3b_bitsf(0x3C23D70Au));
  m = gt_fpu_mul((float) ((u32) table->span_106[selector]), r3b_bitsf(0x3E8E38E4u));
  rest = gt_fpu_sub(1.0f, k);
  if (x < 0.0f)
    x = r3b_neg(x);
  if (x < m)
    return gt_fpu_add(k, gt_fpu_div(gt_fpu_mul(x, rest), m));
  return 1.0f;
}

