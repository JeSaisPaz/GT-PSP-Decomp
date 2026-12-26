/* GT PSP EBOOT 0x00143e60 - leaf helper */
#include "r3_gen_rows.h"

float gen_r3_rows_00143e60(GenObj_r3_rows_arg0_a987e7 *value)
{
  u32 word;
  GenObj_r3_rows_00143e60_tmp2 *entry;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  entry = GT_LOAD_P(GenObj_r3_rows_00143e60_tmp2, value->f_8);
  fvalue5 = entry->f_534;
  fvalue3 = gt_fpu_mul(gt_fpu_mul(gt_fpu_add(entry->f_57c, entry->f_580), gt_fpu_cvt_s_w((s32) entry->f_58e)), 0.00010479058f);
  fvalue6 = gt_fpu_div(fvalue3, gt_fpu_add(gt_fpu_add(gen_data_004eeea4, fvalue3), gen_data_004eeea4));
  if (entry->f_5f9 == '\x02')
  {
    fvalue5 = entry->f_530;
  }
  if (fvalue5 <= fvalue6)
  {
    return -1.0f;
  }
  fvalue4 = 1.0f;
  fvalue2 = gen_callee_00143ba4(value);
  word = (u32) entry->f_5f8;
  fvalue = -1.0f;
  fvalue7 = gt_fpu_mul(gt_fpu_div(gt_fpu_add(gt_fpu_sub(fvalue5, fvalue6), gt_fpu_sub(fvalue5, fvalue6)), gt_fpu_sub(1.0f, fvalue6)), fvalue2);
  if (((s32) gen_s32_004da05b) < ((s32) word))
  {
    if (fvalue4 < fvalue7)
    {
      if (((s32) word) < ((s32) gen_s32_004da05d))
      {
        return 0.0f;
      }
      if (((s32) gen_s32_004da05c) < ((s32) word))
      {
        return 0.0f;
      }
    }
    fvalue = gt_fpu_sub(fvalue7, fvalue4);
  }
  return fvalue;
}


