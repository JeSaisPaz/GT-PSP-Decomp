/* GT PSP EBOOT 0x00157C94 - initialise the four flash-table floats from EBOOT bytes once. */
#include "r3_batch.h"

void batch_00157c94_init_flash_table(void)
{
  const float scale = r3b_bitsf(0x3C23D70Au);
  R3FlashTable *table = &r3b_table_004da4f0;
  if (r3_global_004ef5ec != 0u)
    return;
  table->value_10 = gt_fpu_mul((float) r3_hot_data_004da4f8[0x0D], scale);
  table->value_0C = gt_fpu_mul((float) r3_hot_data_004da4f8[0x0C], scale);
  table->value_04 = gt_fpu_mul((float) r3_hot_data_004da4f8[1], scale);
  table->value_00 = gt_fpu_mul((float) r3_hot_data_004da4f8[0], scale);
  r3_global_004ef5ec = 1u;
}

