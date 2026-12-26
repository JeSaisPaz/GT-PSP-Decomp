/* GT PSP EBOOT 0x00138bcc - leaf helper */
#include "r3_gen_rows.h"
#include "../include/gt_fpu.h"

void gen_r3_rows_00138bcc(GenObj_r3_rows_arg0_9ef528 *value)
{
  GenFrame_00138bcc frame;
  float *handle;
  float *handle2;
  u8 result;
  s32 offset;
  GenObj_r3_rows_00138bcc_tmp2 *entry;
  GenObj_r3_rows_00138bcc_tmp3 *entry2;
  float *cursor;
  GenObj_r3_rows_00138bcc_tmp4 *entry3;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  cursor = frame.f_60;
  entry2 = GT_LOAD_P(GenObj_r3_rows_00138bcc_tmp3, value->f_8);
  entry3 = GT_LOAD_P(GenObj_r3_rows_00138bcc_tmp4, value->f_c);
  if ((entry2->f_69c != '\0') && ((offset = gen_callee_001517bc(value), offset == 0)))
  {
    gen_callee_001507a0(value);
    gen_callee_00138a3c(value);
    result = gen_callee_00138870(value, ((u32) entry2->f_69c_u8) << 4);
    entry2->f_69c_u8 = result;
    if ((result & 0xf) != 0)
    {
      fvalue3 = 0.0f;
      offset = 0;
      do
      {
        fvalue2 = *((float *) ((((void *) entry3) + ((offset >> 1) * 0x74)) + 0x364));
        entry = gen_callee2_00151300(value, offset);
        offset = offset + 1;
        fvalue2 = gt_fpu_sub(fvalue2, entry->f_c8);
        *cursor = fvalue2;
        if (fvalue2 < fvalue3)
        {
          *cursor = 0.0f;
        }
        cursor = cursor + 1;
      }
      while (offset != 4);
      fvalue2 = gt_fpu_mul(gt_fpu_add(frame.f_60[0], frame.f_60[1]), 0.5f);
      frame.f_60[0] = gt_fpu_add(frame.f_60[0], gt_fpu_mul(gt_fpu_sub(frame.f_60[2], frame.f_60[0]), entry3->f_20));
      fvalue5 = gt_fpu_mul(gt_fpu_add(frame.f_60[2], frame.f_60[3]), 0.5f);
      fvalue = gt_fpu_add(frame.f_60[1], gt_fpu_mul(entry3->f_20, gt_fpu_sub(frame.f_60[3], frame.f_60[1])));
      if ((frame.f_60[0] != fvalue3) || ((fvalue4 = 0.0f, fvalue != fvalue3)))
      {
        if (fvalue < frame.f_60[0])
        {
          fvalue3 = (float) gen_callee_00346430(gt_fpu_sub(frame.f_60[0], fvalue), gt_fpu_from_bits(entry3->f_1c));
          fvalue4 = gt_fpu_mul(fvalue, 0.5f);
          entry2->f_700 = gt_fpu_add(fvalue3, entry2->f_700);
        }
        else
          if (frame.f_60[0] < fvalue)
        {
          fvalue3 = (float) gen_callee_00346430(gt_fpu_sub(frame.f_60[0], fvalue), gt_fpu_from_bits(entry3->f_1c));
          fvalue4 = gt_fpu_mul(frame.f_60[0], 0.5f);
          entry2->f_700 = gt_fpu_add(fvalue3, entry2->f_700);
        }
        else
        {
          fvalue4 = gt_fpu_mul(frame.f_60[0], 0.5f);
        }
      }
      if ((fvalue2 == 0.0f) && (fvalue5 == 0.0f))
      {
        fvalue3 = entry2->f_18;
      }
      else
      {
        if (fvalue5 < fvalue2)
        {
          fvalue3 = (float) gen_callee_00346430(gt_fpu_sub(fvalue2, fvalue5), gt_fpu_from_bits(entry3->f_18));
          fvalue2 = gt_fpu_mul(fvalue5, 0.5f);
          entry2->f_6fc = gt_fpu_add(fvalue3, entry2->f_6fc);
        }
        else
          if (fvalue2 < fvalue5)
        {
          fvalue3 = (float) gen_callee_00346430(gt_fpu_sub(fvalue2, fvalue5), gt_fpu_from_bits(entry3->f_18));
          fvalue2 = gt_fpu_mul(fvalue2, 0.5f);
          entry2->f_6fc = gt_fpu_add(fvalue3, entry2->f_6fc);
        }
        else
        {
          fvalue2 = gt_fpu_mul(fvalue2, 0.5f);
        }
        fvalue4 = gt_fpu_add(fvalue4, fvalue2);
        fvalue3 = entry2->f_18;
      }
      entry2->f_18 = gt_fpu_add(fvalue4, fvalue3);
    }
    gen_callee_001383e4(((void *) entry2) + 0x1c, ((void *) entry2) + 0x28, ((void *) entry2) + 0x34, &entry2->f_6fc, &entry2->f_700, ((void *) entry2) + 0x704);
    fvalue2 = 0.0f;
    offset = 0;
    fvalue3 = 0.0f;
    entry3 = (void *) entry2;
    do
    {
      cursor = (void *) (((void *) entry3) + 0x6cc);
      handle = (void *) (((void *) entry3) + 0x4c);
      handle2 = (void *) (((void *) entry3) + 0x58);
      offset = offset + 1;
      entry3 = ((void *) entry3) + 4;
      fvalue3 = gt_fpu_add(fvalue3, gt_fpu_mul(*cursor, *handle));
      fvalue2 = gt_fpu_add(fvalue2, gt_fpu_mul(*cursor, *handle2));
    }
    while (offset != 3);
    fvalue3 = gt_fpu_add(gt_fpu_mul(entry2->f_54, fvalue3), gt_fpu_mul(fvalue2, entry2->f_60));
    if (0.0f < fvalue3)
    {
      fvalue3 = 0.0f;
    }
    if (entry2->f_6d4 < fvalue3)
    {
      entry2->f_6d4 = fvalue3;
    }
  }
  return;
}

