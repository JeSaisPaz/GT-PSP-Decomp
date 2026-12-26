/* GT PSP EBOOT 0x00141f6c - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_00141f6c(GenObj_r3_rows_arg0_9d66a0 *value)
{
  GenFrame_00141f6c frame;
  GenObj_r3_rows_00141f6c_tmp *entry;
  GenObj_r3_rows_00141f6c_tmp2 *entry2;
  float *cursor;
  GenObj_r3_rows_00141f6c_tmp3 *entry3;
  GenObj_r3_rows_00141f6c_tmp4 *entry4;
  float fvalue;
  float result;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  cursor = frame.f_60;
  entry2 = 0;
  entry3 = GT_LOAD_P(GenObj_r3_rows_00141f6c_tmp3, value->f_8);
  entry4 = GT_LOAD_P(GenObj_r3_rows_00141f6c_tmp4, value->f_c);
  do
  {
    entry = gen_callee3_00151300(value, entry2);
    entry2 = ((void *) entry2) + 1;
    *cursor = (float) entry->f_bc;
    cursor = cursor + 1;
  }
  while (entry2 != ((void *) 4));
  entry3->f_40 = entry3->f_10;
  entry3->f_44 = entry3->f_14;
  entry2 = gen_callee_00148cb8();
  if ((entry2 == 0) || ((entry2 = gen_callee3_001517bc(value), entry2 == 0)))
  {
    fvalue2 = entry4->f_18;
    fvalue5 = gt_fpu_add(frame.f_60[2], frame.f_60[3]);
    fvalue3 = entry4->f_1c;
    fvalue6 = gt_fpu_add(frame.f_60[0], gt_fpu_mul(gt_fpu_sub(frame.f_60[2], frame.f_60[0]), entry4->f_20));
    fvalue4 = gt_fpu_add(frame.f_60[1], gt_fpu_mul(entry4->f_20, gt_fpu_sub(frame.f_60[3], frame.f_60[1])));
    fvalue = (float) gen_callee_003459b8(entry3->f_6fc);
    fvalue2 = gt_fpu_mul(fvalue2, fvalue);
    fvalue = (float) gen_callee_003459b8(entry3->f_700);
    fvalue3 = gt_fpu_mul(fvalue3, fvalue);
    if (fvalue2 < 0.0f)
    {
      fvalue2 = gt_fpu_neg(fvalue2);
    }
    if (fvalue3 < 0.0f)
    {
      fvalue3 = gt_fpu_neg(fvalue3);
    }
    result = gen_callee_00346430(gt_fpu_mul(gt_fpu_sub(gt_fpu_add(frame.f_60[0], frame.f_60[1]), fvalue5), 0.5f), fvalue2);
    entry3->f_708 = result;
    result = gen_callee_00346430(gt_fpu_sub(fvalue6, fvalue4), fvalue3);
    entry3->f_70c = result;
    entry3->f_48 = gt_fpu_mul(gt_fpu_add(fvalue6, fvalue4), 0.5f);
  }
  else
  {
    entry2 = gen_callee_00138780(value, 0);
    entry3->f_48 = entry2->f_c;
  }
  gen_callee3_001383e4(((void *) entry3) + 0x4c, ((void *) entry3) + 0x58, ((void *) entry3) + 0x64, &entry3->f_708, &entry3->f_70c, (void *) (&entry3->pad_704[0]));
  return;
}

