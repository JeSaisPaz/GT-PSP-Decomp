/* GT PSP EBOOT 0x00146c4c - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_00146c4c(GenObj_r3_rows_arg0_86ae6c *value)
{
  GenObj_r3_rows_00146c4c_tmp *entry;
  GenObj_r3_rows_00146c4c_tmp2 *entry2;
  GenObj_r3_rows_00146c4c_fval *entry3;
  s32 offset;
  s32 idx;
  GenObj_r3_rows_00146c4c_tmp4 *entry4;
  GenObj_r3_rows_00146c4c_tmp5 *entry5;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  offset = 0;
  fvalue4 = 0.0f;
  entry4 = GT_LOAD_P(GenObj_r3_rows_00146c4c_tmp4, value->f_8);
  entry5 = GT_LOAD_P(GenObj_r3_rows_00146c4c_tmp5, value->f_c);
  fvalue = (float) gen_callee2_0015149c(value);
  do
  {
    entry = gen_callee3_00151300(value, offset);
    entry2 = gen_callee2_001514a8(value, offset);
    offset = offset + 1;
    fvalue4 = gt_fpu_sub(gt_fpu_add(fvalue4, gt_fpu_mul(entry2->f_4, entry->f_88)), entry->f_48);
  }
  while (offset != 4);
  fvalue3 = 0.0f;
  offset = 0;
  entry4->f_6a4 = gt_fpu_add(gt_fpu_add(entry4->f_6a4, fvalue4), entry4->f_6a0);
  do
  {
    entry = gen_callee3_00151300(value, offset);
    idx = offset >> 1;
    offset = offset + 1;
    if (entry->f_53 == '\0')
    {
      fvalue3 = gt_fpu_add(fvalue3, *((float *) (((void *) (((void *) entry5) + (idx * 4))) + 0x358)));
    }
  }
  while (offset != 4);
  fvalue3 = gt_fpu_div(1.0f, gt_fpu_add(fvalue3, entry4->f_5d8));
  fvalue4 = gt_fpu_add(entry4->f_6b4, gt_fpu_mul(fvalue3, gt_fpu_add(entry4->f_6a4, entry4->f_684)));
  entry4->f_6b4 = fvalue4;
  fvalue4 = gt_fpu_add(entry4->f_6c4, gt_fpu_mul(fvalue, fvalue4));
  entry4->f_6c4 = fvalue4;
  if (fvalue4 != 0.0f)
  {
    fvalue4 = 0.0f;
    offset = 0;
    do
    {
      entry5 = gen_callee3_00151300(value, offset);
      entry3 = gen_callee2_001514a8(value, offset);
      offset = offset + 1;
      fvalue4 = gt_fpu_sub(gt_fpu_add(fvalue4, gt_fpu_mul(entry3->f_4, entry5->f_8c)), gt_fpu_mul(entry3->f_0, entry5->f_74));
    }
    while (offset != 4);
    fvalue2 = entry4->f_6c4;
    fvalue = gt_fpu_add(fvalue2, gt_fpu_mul(fvalue, gt_fpu_mul(fvalue4, fvalue3)));
    if (0.0f < gt_fpu_mul(fvalue2, fvalue))
    {
      entry4->f_6a4 = gt_fpu_add(fvalue4, entry4->f_6a4);
      entry4->f_6b4 = gt_fpu_add(gt_fpu_mul(fvalue4, fvalue3), entry4->f_6b4);
    }
    else
    {
      fvalue = 0.0f;
      entry4->f_6b4 = gt_fpu_sub(entry4->f_6b4, gt_fpu_mul(fvalue2, entry4->f_4f8));
    }
    entry4->f_6c4 = fvalue;
  }
  return;
}

