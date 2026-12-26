/* GT PSP EBOOT 0x001531E0 - compute the five rate constants from the byte table at 0x08CDE508. */
#include "r3_leaves.h"

void leaf_001531e0_init_rates(float *out)
{
  const u8 *table = r3_hot_data_004da508;
  u32 count = (u32) table[0];
  out[0] = gt_fpu_mul((float) count, r3_bits_f32(0x3DCCCCCDu));
  if (count == 0u)
  {
    out[1] = 0.0f;
    out[2] = 0.0f;
  }
  else
  {
    out[1] = gt_fpu_div((float) ((u32) table[1]), (float) count);
    out[2] = gt_fpu_div((float) ((u32) table[2]), (float) count);
  }
  if (table[5] == 0u)
    out[3] = 1.0f;
  else
    out[3] = gt_fpu_div(10.0f, (float) ((u32) table[5]));
  if (table[6] == 0u)
    out[4] = 0.25f;
  else
    out[4] = gt_fpu_div(10.0f, (float) ((u32) table[6]));
}

