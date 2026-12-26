/* GT PSP EBOOT 0x00158140 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_00158140(GenObj_r3_rows_arg0_378584 *value)
{
  GenFrame_00158140 frame;
  GenObj_r3_rows_00158140_tmp2 *entry;
  GenObj_r3_rows_00158140_tmp2 *entry2;
  GenObj_r3_rows_00158140_tmp3 *entry3;
  GenObj_r3_rows_00158140_tmp4 *entry4;
  s32 offset;
  u32 state;
  GenObj_r3_rows_00158140_tmp7 *entry5;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  entry5 = GT_LOAD_P(GenObj_r3_rows_00158140_tmp7, value->f_8);
  entry3 = ((void *) GT_LOAD_P(GenObj_r3_rows_00158140_tmp3, value->f_c)) + 0x270;
  if (GT_LOAD_P(GenObj_r3_rows_00158140_tmp3, value->f_c)->f_270 == '\a')
  {
    gen_callee_00144324(value);
  }
  offset = 0;
  entry4 = (void *) entry3;
  do
  {
    state = (offset << 1) ^ 1;
    if (((state != 0x7f) && ((u32) (entry3->f_14 - 6) < 2)) && ((frame.f_40[0] = 0.0f, 2.777778f <= entry5->f_6c4)))
    {
      entry = gen_callee_001575b0(value, frame.f_40);
      if (entry == 0)
      {
        if (50.000004f < entry5->f_6c4)
          goto label_1;
        frame.f_40[0] = entry5->f_520;
        if (frame.f_40[0] < 0.0f)
        {
          frame.f_40[0] = gt_fpu_neg(frame.f_40[0]);
        }
        frame.f_40[0] = gt_fpu_mul(frame.f_40[0], 3.8197186f);
        if (1.0f < frame.f_40[0])
        {
          frame.f_40[0] = 1.0f;
        }
      }
      fvalue3 = 0.0f;
      fvalue4 = gt_fpu_mul(entry4->f_1c, frame.f_40[0]);
      if (fvalue4 != 0.0f)
      {
        entry = gen_callee3_00151300(value, offset << 1);
        entry2 = gen_callee3_00151300(value, state);
        fvalue2 = entry2->f_34;
        fvalue = gt_fpu_mul(gt_fpu_add(entry->f_34, fvalue2), 0.5f);
        if (fvalue3 < entry5->f_520)
        {
          fvalue = gt_fpu_add(fvalue, gt_fpu_mul(fvalue, 0.125f));
        }
        else
          if (entry5->f_520 < fvalue3)
        {
          fvalue = gt_fpu_sub(fvalue, gt_fpu_mul(fvalue, 0.125f));
        }
        if (fvalue2 < fvalue)
        {
          entry2->f_9c = gt_fpu_add(gt_fpu_mul(fvalue4, 0.4375f), entry2->f_9c);
          entry->f_9c = gt_fpu_sub(entry->f_9c, gt_fpu_mul(fvalue4, 0.5625f));
        }
        else
          if (fvalue < fvalue2)
        {
          entry2->f_9c = gt_fpu_sub(entry2->f_9c, gt_fpu_mul(fvalue4, 0.5625f));
          entry->f_9c = gt_fpu_add(gt_fpu_mul(fvalue4, 0.4375f), entry->f_9c);
        }
      }
    }
    label_1:
    offset = offset + 1;

    entry4 = ((void *) entry4) + 4;
    entry3 = ((void *) entry3) + 1;
    if (offset == 2)
    {
      return;
    }
  }
  while (1);
}

