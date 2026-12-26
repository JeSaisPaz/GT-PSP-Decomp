/* GT PSP EBOOT 0x00152b20 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_00152b20(GenObj_r3_rows_arg0_b481ac *value)
{
  GenObj_r3_rows_00152b20_ptr *entry;
  GenObj_r3_rows_00152b20_tmp *entry2;
  s32 offset;
  GenObj_r3_rows_00152b20_ptr2 *entry3;
  GenObj_r3_rows_00152b20_tmp3 *entry4;
  GenObj_r3_rows_00152b20_tmp4 *entry5;
  u8 *base;
  s32 idx;
  float fvalue;
  float fvalue2;
  entry5 = GT_LOAD_P(GenObj_r3_rows_00152b20_tmp4, value->f_8);
  base = GT_LOAD_P(void, value->f_c);
  entry = gen_callee2_001511b0(value);
  fvalue2 = (float) gen_callee_0015149c(value);
  fvalue = entry5->f_704;
  if (3.1415927f <= fvalue)
  {
    entry5->f_704 = gt_fpu_sub(fvalue, 6.2831855f);
    entry->f_3c = gt_fpu_sub((float) entry->f_3c, 6.2831855f);
  }
  else
    if (fvalue <= (-3.1415927f))
  {
    entry5->f_704 = gt_fpu_add(fvalue, 6.2831855f);
    entry->f_3c = gt_fpu_add((float) entry->f_3c, 6.2831855f);
  }
  entry2 = gen_callee_00148cb8();
  if (entry2 != 0)
  {
    entry4 = 0;
    entry2 = (void *) entry5;
    entry3 = (void *) entry;
    do
    {
      fvalue = entry2->f_6fc;
      if (3.1415927f <= fvalue)
      {
        entry2->f_6fc = gt_fpu_sub(fvalue, 6.2831855f);
        entry3->f_34 = gt_fpu_sub((float) entry3->f_34, 6.2831855f);
      }
      else
        if (fvalue <= (-3.1415927f))
      {
        entry2->f_6fc = gt_fpu_add(fvalue, 6.2831855f);
        entry3->f_34 = gt_fpu_add((float) entry3->f_34, 6.2831855f);
      }
      entry4 = ((void *) entry4) + 1;
      entry2 = ((void *) entry2) + 4;
      entry3 = ((void *) entry3) + 4;
    }
    while (entry4 != ((void *) 2));
  }
  idx = 0;
  entry3 = (void *) entry;
  do
  {
    entry4 = gen_callee3_00151300(value, idx);
    fvalue = gt_fpu_mul(fvalue2, gt_fpu_mul(entry4->f_34, *((float *) ((void *) ((base + ((idx >> 1) * 4)) + 800)))));
    if (entry5->f_f != '\0')
    {
      fvalue = 0.0f;
    }
    offset = 2;
    fvalue = gt_fpu_add(fvalue, entry4->f_20);
    do
    {
      if (3.1415927f <= fvalue)
      {
        fvalue = gt_fpu_sub(fvalue, 6.2831855f);
        entry3->f_88 = gt_fpu_sub((float) entry3->f_88, 6.2831855f);
      }
      else
      {
        if ((-3.1415927f) < fvalue)
          break;
        fvalue = gt_fpu_add(fvalue, 6.2831855f);
        entry3->f_88 = gt_fpu_add((float) entry3->f_88, 6.2831855f);
      }
      offset = offset + (-1);
    }
    while (offset != 0);
    idx = idx + 1;
    entry4->f_20 = fvalue;
    entry3 = ((void *) entry3) + 4;
    if (idx == 4)
    {
      entry->f_1c = entry->f_0;
      entry->f_108 = entry->f_18;
      entry->f_20 = entry->f_4;
      entry->f_24 = entry->f_8;
      entry->f_28 = entry->f_c;
      entry->f_2c = entry->f_10;
      entry->f_30 = entry->f_14;
      gen_callee_00152540(value);
      gen_callee_0014c3e0(value);
      return;
    }
  }
  while (1);
}

