/* GT PSP EBOOT 0x00140304 - fill the ten level-ratio entries at 0x08CF2AB0. */
#include "r3_rows.h"

void leaf_00140304_init_level_table(void)
{
  const float hundredth = r3b_bitsf(0x3C23D70Au);
  u32 value = 5u;
  do
  {
    u32 index = (value - 5u) / 5u;
    float ratio = (((s32) value) < 50) ? (gt_fpu_mul(gt_fpu_cvt_s_w((s32) value), hundredth)) : (1.0f);
    r3_rows_table_004eeab0[index] = ratio;
    value += 5u;
  }
  while (value != 55u);
}


