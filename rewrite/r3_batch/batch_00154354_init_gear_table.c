/* GT PSP EBOOT 0x00154354 - build six rows of the gear table from EBOOT source bytes. */
#include "r3_batch.h"

u32 batch_00154354_init_gear_table(void)
{
  const u8 *source = r3_hot_data_004da1b4;
  R3GearTableRow *target = r3b_table_004ef440;
  const float milli = r3b_bitsf(0x3A83126Fu);
  const float hundred = r3b_bitsf(0x42C80000u);
  const float ninth = r3b_bitsf(0x3E8E38E4u);
  u32 first = 0u;
  s32 i;
  for (i = 0; i < 6; ++i)
  {
    u32 b1 = source[1];
    u32 b2 = source[2];
    u32 b3 = source[3];
    u32 b4 = source[4];
    u32 b5 = source[5];
    first = source[0];
    target[i].value_04 = gt_fpu_mul((float) b1, milli);
    target[i].value_0C = gt_fpu_mul((float) b3, milli);
    target[i].value_10 = gt_fpu_mul((float) b4, ninth);
    target[i].value_14 = gt_fpu_mul((float) b5, ninth);
    target[i].flag_00 = (u8) first;
    target[i].value_08 = gt_fpu_div((float) b2, hundred);
    source += 6;
  }

  return first;
}

