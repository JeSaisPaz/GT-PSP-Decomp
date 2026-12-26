/* GT PSP EBOOT 0x0015471c - build wheel-speed and ratio tables and derived constants. */
#include "r3_gen_rows.h"

void gen_r3_rows_0015471c(void)
{
  u8 *ratio_cursor = gen_arru8_004da1e4;
  u8 *speed_cursor;
  float *entries = gen_arrfloat_004ef4d4;
  u32 count = (u32) gen_data_004da1db;
  u32 divisor = (u32) gen_data_004da1d9;

  gen_data_004ef4d0 = gt_fpu_mul((float) gen_f32_004da1d8, 0.1f);
  if (count != 0)
  {
    do
    {
      u8 ratio = *ratio_cursor;
      speed_cursor = ratio_cursor - 8;
      ratio_cursor = ratio_cursor + 1;
      /* Two interleaved float tables: speeds at +0x00, ratios at +0x20. */
      entries[0] = gt_fpu_mul((float) (*speed_cursor), 0.2777778f);
      entries[8] = gt_fpu_div((float) ratio, (float) divisor);
      entries = entries + 1;
    }
    while (ratio_cursor != (gen_arru8_004da1e4 + count));
  }
  gen_callee_00142734(gen_arru8_004ef514, count, gen_arru8_004ef4d4,
      gen_arru8_004ef4f4, 0, 0);
  gen_data_004ef53c = gt_fpu_mul((float) gen_f32_004da1f3, 0.0017453292f);
  gen_data_004ef520 = gt_fpu_mul((float) gen_f32_004da1ec, 0.2777778f);
  gen_data_004ef524 = gt_fpu_mul((float) gen_f32_004da1f0, 0.2777778f);
  gen_data_004ef528 = gt_fpu_div(gt_fpu_cvt_s_w((s32) gen_s32_004da1ed), 100.0f);
  gen_data_004ef52c = gt_fpu_div(gt_fpu_cvt_s_w((s32) gen_s32_004da1f1), 100.0f);
  gen_data_004ef530 = gt_fpu_mul((float) gen_f32_004da1ee, 0.0017453292f);
  gen_data_004ef534 = gt_fpu_mul((float) gen_f32_004da1f2, 0.0017453292f);
  gen_data_004ef538 = gt_fpu_mul((float) gen_f32_004da1ef, 0.0017453292f);
}
