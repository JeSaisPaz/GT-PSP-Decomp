/* GT PSP EBOOT 0x0013c610 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_0013c610(float fvalue, GenObj_r3_rows_arg1_89b83f *value2)
{
  GenFrame_0013c610 frame;
  u16 word;
  GenObj_r3_rows_0013c610_tmp *entry;
  u32 result;
  GenObj_r3_rows_0013c610_tmp3 *entry2;
  GenObj_r3_rows_0013c610_tmp4 *entry3;
  GenObj_r3_rows_0013c610_tmp5 *entry4;
  GenObj_r3_rows_0013c610_tmp6 *entry5;
  float fvalue2;
  float fvalue3;
  float result2;
  float fvalue4;
  u32 word2;
  entry5 = GT_LOAD_P(GenObj_r3_rows_0013c610_tmp6, value2->f_c);
  fvalue4 = entry5->f_1360;
  entry4 = GT_LOAD_P(GenObj_r3_rows_0013c610_tmp5, value2->f_8);
  if (fvalue <= fvalue4)
  {
    fvalue4 = fvalue;
  }
  entry4->f_6f8 = 0;
  entry3 = 0;
  entry4->f_6f0 = 0;
  entry4->f_6f4 = 0;
  entry4->f_6e4 = 0;
  entry4->f_6e8 = 0;
  entry4->f_6ec = 0;
  entry = (void *) entry4;
  do
  {
    entry3 = ((void *) entry3) + 1;
    entry->f_6cc = gt_fpu_mul(fvalue4, entry->f_1c);
    entry = ((void *) entry) + 4;
  }
  while (entry3 != ((void *) 3));
  entry4->f_6d8 = entry4->f_704;
  entry = ((void *) entry5) + 0x270;
  entry4->f_6dc = fvalue4;
  gen_callee_0013c20c(fvalue4, value2);
  result = gen_callee_00159d80(fvalue4, value2, 0);
  gen_callee_00159cac(value2, result);
  fvalue2 = *((float *) ((((void *) entry5) + (((u32) entry4->f_5f8) * 4)) + 0x2f0));
  entry4->f_5f0 = 0x3f800000;
  entry4->f_590 = gt_fpu_mul(fvalue4, fvalue2);
  gen_callee_00157bd8(entry, &entry4->f_590, &entry4->f_5f0);
  fvalue2 = entry4->f_590;
  fvalue3 = gt_fpu_mul((float) entry5->f_23e, 0.10471976f);
  if (fvalue2 < fvalue3)
  {
    entry4->f_590 = fvalue3;
    fvalue2 = fvalue3;
  }
  else
  {
    fvalue3 = gt_fpu_mul((float) entry5->f_23c, 0.10471976f);
    if (fvalue3 < fvalue2)
    {
      entry4->f_590 = fvalue3;
      fvalue2 = fvalue3;
    }
  }
  entry4->f_57a = 0;
  word2 = 0;
  word = (u16) gt_fpu_trunc_w(gt_fpu_div(gt_fpu_mul(fvalue2, 60.0f), 6.2831855f));
  entry4->f_58e_u16 = word;
  if (entry5->f_26c != 0.0f)
  {
    entry4->f_588 = word;
    if (0.0f < entry5->f_258)
    {
      entry4->f_58a = word;
    }
    result2 = gen_callee_00148240((void *) (((u8 *) entry5) + 0x170), (s32) entry4->f_58e, (s32) entry4->f_58e, frame.f_40);
    entry4->f_5a4 = result2;
    entry4->f_584 = 0x3f800000;
    entry4->f_58c = entry4->f_58e_u16;
    entry4->f_5a0 = word2;
    entry4->f_59c = 0x3f800000;
    entry4->f_57b = 0;
  }
  entry4->f_5f9 = 1;
  entry3 = 0;
  entry4->f_5ec = 0x3f800000;
  entry4->f_732 = 0xff;
  entry4->f_6c4 = fvalue4;
  entry4->f_6c8 = 0;
  entry4->f_733 = 0;
  do
  {
    entry2 = gen_callee3_00151300(value2, entry3);
    entry3 = ((void *) entry3) + 1;
    entry2->f_30 = fvalue4;
    entry2->f_34 = fvalue4;
  }
  while (entry3 != ((void *) 4));
  {
    u32 step;
    for (step = 0u; step != 2u; ++step)
    {
      float value = entry5->values_320[step];
      if (entry5->f_274 != '\0')
      {
        value = entry5->values_320[entry5->f_272];
      }
      if (step == 0u)
        entry4->f_5fc = gt_fpu_mul(fvalue4, value);
      else
        entry4->f_600 = gt_fpu_mul(fvalue4, value);
    }

  }
  if (entry5->f_52 == '\b')
  {
    gen_callee_00150aec(value2);
  }
  gen_callee_00153b30(value2);
  gen_callee_0015b41c(value2);
  return;
}


