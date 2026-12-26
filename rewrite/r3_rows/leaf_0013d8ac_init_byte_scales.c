/* GT PSP EBOOT 0x0013D8AC - fill the four byte-derived scale arrays from the source table. */
#include "r3_rows.h"

void leaf_0013d8ac_init_byte_scales(void)
{
  u32 enabled = (r3_rows_data_004da656 != 0u) ? (1u) : (0u);
  const float scale = r3b_bitsf(0x3C23D70Au);
  const float divisor = r3b_bitsf(0x42C80000u);
  const u8 *source = &r3_rows_data_004da659[0];
  u32 index;
  r3_rows_flag_004eea48 = (u8) enabled;
  if (enabled == 0u)
    return;
  for (index = 0u; index < 2u; ++index)
  {
    float byte0 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) source[index]), scale);
    float byte4 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) source[index + 4u]), scale);
    float byte2 = gt_fpu_div(gt_fpu_cvt_s_w((s32) source[index + 2u]), divisor);
    float byte6 = gt_fpu_div(gt_fpu_cvt_s_w((s32) source[index + 6u]), divisor);
    r3_rows_table_004eea40[index] = byte0;
    r3_rows_table_004eea30[index] = byte4;
    r3_rows_table_004eea38[index] = byte2;
    r3_rows_table_004eea28[index] = byte6;
  }

}


