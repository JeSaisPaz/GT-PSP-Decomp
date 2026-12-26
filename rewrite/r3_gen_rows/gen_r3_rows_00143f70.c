/* GT PSP EBOOT 0x00143f70 - leaf helper */
#include "r3_gen_rows.h"

float gen_r3_rows_00143f70(GenObj_r3_rows_arg0_6f43b8 *value)
{
  GenObj_r3_rows_00143f70_tmp *entry;
  s32 offset;
  GenObj_r3_rows_00143f70_tmp3 *entry2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  offset = 2;
  fvalue6 = 0.0010006763f;
  fvalue4 = 0.0f;
  fvalue2 = (float) gen_callee_00143e60(value);
  entry2 = GT_LOAD_P(GenObj_r3_rows_00143f70_tmp3, value->f_8);
  fvalue3 = (float) gen_callee_0015149c(value);
  fvalue = fvalue4;
  do
  {
    entry = gen_callee2_00151300(value, offset);
    if (entry->f_84 != fvalue4)
    {
      entry = gen_callee2_00151300(value, offset);
      fvalue5 = entry->f_98;
      entry = gen_callee2_00151300(value, offset);
      fvalue5 = gt_fpu_mul(fvalue5, entry->f_34);
      if (fvalue5 < fvalue4)
      {
        fvalue5 = gt_fpu_neg(fvalue5);
      }
      fvalue = gt_fpu_add(fvalue, gt_fpu_mul(fvalue5, fvalue6));
    }
    offset = offset + 1;
  }
  while (offset != 4);
  fvalue4 = gen_data_004eeeb4;
  if (fvalue <= gen_data_004eeeb4)
  {
    fvalue4 = fvalue;
  }
  gen_callee_00143c74(gt_fpu_mul(fvalue4, fvalue3), value);
  if (0.0f < fvalue2)
  {
    fvalue4 = gt_fpu_cvt_s_w((s32) entry2->f_58e);
    fvalue = gt_fpu_div(gt_fpu_mul(gen_data_004eeea4, 9542.842f), fvalue4);
    if (gen_data_004eeeb0 < fvalue)
    {
      fvalue = gen_data_004eeeb0;
    }
    fvalue6 = gt_fpu_mul(fvalue, fvalue2);
    fvalue3 = gt_fpu_mul(gt_fpu_mul(fvalue3, fvalue2), gt_fpu_div(gt_fpu_mul(fvalue, fvalue4), 9542.842f));
    fvalue = (float) gen_callee_00143c04(fvalue3, value);
    fvalue6 = gt_fpu_mul(fvalue6, gt_fpu_div(fvalue, fvalue3));
  }
  else
  {
    fvalue = gt_fpu_cvt_s_w((s32) entry2->f_58e);
    fvalue6 = gt_fpu_div(gt_fpu_mul(gen_data_004eeea4, 9542.842f), fvalue);
    if (gen_data_004eeeac < fvalue6)
    {
      fvalue6 = gen_data_004eeeac;
    }
    gen_callee_00143c74(gt_fpu_mul(fvalue3, gt_fpu_neg(gt_fpu_mul(fvalue2, gt_fpu_div(gt_fpu_mul(fvalue6, fvalue), 9542.842f)))), value);
    fvalue6 = gt_fpu_mul(fvalue6, fvalue2);
  }
  return fvalue6;
}


