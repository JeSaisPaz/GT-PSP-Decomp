/* GT PSP EBOOT 0x001554d8 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_001554d8(void)
{
  u8 *handle;
  u8 word;
  u8 *cursor;
  float *cursor2;
  float *cursor3;
  cursor = gen_arru8_004da218;
  cursor3 = gen_arrfloat_004ef570;
  cursor2 = gen_arrfloat_004ef588;
  do
  {
    word = *cursor;
    handle = cursor + 8;
    cursor = cursor + 1;
    *cursor2 = (float) (*handle);
    cursor2 = cursor2 + 1;
    *cursor3 = (float) (((u32) word) * 10);
    cursor3 = cursor3 + 1;
  }
  while (cursor != (gen_arru8_004da218 + 6));
  gen_data_004ef550 = ((u32) gen_data_004da1fc) * 6;
  gen_data_004ef54c = 0.0f;
  if (gen_data_004ef550 != 0)
  {
    gen_data_004ef54c = gt_fpu_div(gt_fpu_cvt_s_w((s32) (100 - ((u32) gen_data_004da1fd))), (float) (((u32) gen_data_004da1fc) * 600));
  }
  gen_data_004da22c = gt_fpu_div(gt_fpu_cvt_s_w((s32) gen_s32_004da1ff), 100.0f);
  gen_data_004ef548 = gt_fpu_cvt_s_w((s32) gen_s32_004da210);
  gen_data_004ef544 = gt_fpu_cvt_s_w((s32) gen_s32_004da211);
  gen_data_004ef540 = gt_fpu_cvt_s_w((s32) gen_s32_004da212);
  gen_data_004ef568 = gt_fpu_mul((float) gen_f32_004da204, 0.1f);
  gen_data_004ef55c = gt_fpu_mul((float) gen_f32_004da205, 0.1f);
  gen_data_004ef558 = gt_fpu_mul((float) gen_f32_004da214, 0.1f);
  gen_data_004ef554 = gt_fpu_mul((float) gen_f32_004da215, 0.1f);
  gen_data_004ef560 = gt_fpu_mul((float) gen_f32_004da216, 0.1f);
  gen_data_004ef56c = gt_fpu_mul((float) gen_f32_004da217, 0.1f);
  gen_data_004ef564 = gt_fpu_mul(gt_fpu_cvt_s_w((s32) gen_s32_004da213), 0.1f);
  return;
}


