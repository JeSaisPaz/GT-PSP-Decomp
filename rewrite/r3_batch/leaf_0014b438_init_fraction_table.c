/* GT PSP EBOOT 0x0014B438 - fill the 4-row fraction table at 0x08CF2F54 from the settings bytes. */
#include "r3_batch.h"

void leaf_0014b438_init_fraction_table(void)
{
  const u8 *table = r3_hot_data_004da508;
  const float hundred = r3b_bitsf(0x42C80000u);
  R3ByteFractionTable *dest = &r3_hot_data_004eef54;
  dest->rows[0].whole = (u32) table[0x1B8];
  dest->rows[1].whole = (u32) table[0x1BB];
  dest->rows[2].whole = (u32) table[0x1BE];
  dest->rows[3].whole = (u32) table[0x1C1];
  dest->rows[0].first = gt_fpu_div((float) ((u32) table[0x1B9]), hundred);
  dest->rows[0].second = gt_fpu_div((float) ((u32) table[0x1BA]), hundred);
  dest->rows[1].first = gt_fpu_div((float) ((u32) table[0x1BC]), hundred);
  dest->rows[1].second = gt_fpu_div((float) ((u32) table[0x1BD]), hundred);
  dest->rows[2].first = gt_fpu_div((float) ((u32) table[0x1BF]), hundred);
  dest->rows[2].second = gt_fpu_div((float) ((u32) table[0x1C0]), hundred);
  dest->rows[3].first = gt_fpu_div((float) ((u32) table[0x1C2]), hundred);
  dest->rows[3].second = gt_fpu_div((float) ((u32) table[0x1C3]), hundred);
}

