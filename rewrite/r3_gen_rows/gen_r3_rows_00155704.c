/* GT PSP EBOOT 0x00155704 - leaf helper */
#include "r3_gen_rows.h"
#include "../r3_batch/r3_batch.h"

void gen_r3_rows_00155704(GenObj_r3_rows_arg0_4de2a5 *value, GenObj_r3_rows_arg1_49f722 *object2, GenObj_r3_rows_arg2_465922 *object3, s32 value4)
{
  GenFrame_00155704 frame;
  GenObj_r3_rows_00155704_ptr *entry;
  u32 word;
  s32 state;
  s32 offset;
  u32 word2;
  u32 word3;
  GenObj_r3_rows_00155704_ptr2 *entry2;
  GenObj_r3_rows_00155704_ptr2 *raw;
  u32 *handle;
  s32 offset2;
  s32 state2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  raw = (void *) object3;
  entry2 = (void *) object2;
  do
  {
    word = raw->f_4;
    word2 = raw->f_8;
    word3 = raw->f_c;
    entry2->f_0 = raw->f_0;
    raw = ((void *) raw) + 0x10;
    handle = ((void *) entry2) + 0x10;
    entry2->f_4 = word;
    entry2->f_8 = word2;
    entry2->f_c = word3;
    entry2 = (void *) handle;
  }
  while (((void *) raw) != (((void *) object3) + 0x30));
  *handle = raw->f_0;
  if (0 < value4)
  {
    gen_callee_003458ac(object3->f_10, frame.f_4c, &frame.f_50);
    state2 = ((u32) gen_data_004da1f6) * 300;
    if (state2 < value4)
    {
      state = state2;
    }
    else
    {
      state = value4;
    }
    offset2 = value4;
    if (state2 != 0)
    {
      offset2 = state;
    }
    state2 = ((offset2 * 0x3c) + 0x5dc) / 3000;
    fvalue7 = gt_fpu_sub(gt_fpu_mul((float) object3->f_18, frame.f_50), gt_fpu_mul(frame.f_4c[0], (float) object3->f_14));
    fvalue = gt_fpu_cvt_s_w(state2);
    if (state2 < 1)
    {
      state2 = 1;
      fvalue = 1.0f;
    }
    state = state2;
    if (gen_u8_004da1fa != 0)
    {
      state = ((u32) gen_data_004da1fa) * 6;
    }
    fvalue = gt_fpu_mul(gt_fpu_div(gt_fpu_mul(gt_fpu_cvt_s_w(value4), 0.00033333336f), fvalue), value->f_4f0);
    if (0 < state2)
    {
      fvalue4 = (float) object2->f_1c;
      fvalue8 = 1.0f;
      offset2 = 0;
      do
      {
        fvalue6 = fvalue;
        if ((gen_data_004ef550 != 0) && ((fvalue6 = gt_fpu_mul(fvalue8, fvalue), ((s32) (((u32) offset2))) < ((s32) gen_data_004ef550))))
        {
          fvalue8 = gt_fpu_sub(fvalue8, gen_data_004ef54c);
        }
        offset = 0;
        entry = (void *) object2;
        do
        {
          offset = offset + 1;
          entry->f_8 = gt_fpu_add((float) entry->f_8, gt_fpu_mul(fvalue, (float) entry->f_14));
          entry = (void *) (&entry->f_4);
        }
        while (offset != 2);
        object2->f_10 = gt_fpu_add((float) object2->f_10, gt_fpu_mul(fvalue, fvalue4));
        if (offset2 <= state)
        {
          fvalue5 = (float) object2->f_20;
          fvalue4 = (float) object2->f_24;
          gen_callee_003458ac(object2->f_10, &frame.f_50, frame.f_4c);
          fvalue3 = r3b_neg(frame.f_50);
          fvalue2 = gt_fpu_add((float) object2->f_18, gt_fpu_add(gt_fpu_mul(gt_fpu_mul(fvalue, fvalue5), frame.f_4c[0]), gt_fpu_mul(gt_fpu_mul(fvalue6, fvalue4), frame.f_50)));
          fvalue4 = gt_fpu_add((float) object2->f_14, gt_fpu_add(gt_fpu_mul(gt_fpu_mul(fvalue, fvalue5), fvalue3), gt_fpu_mul(gt_fpu_mul(fvalue6, fvalue4), frame.f_4c[0])));
          object2->f_18 = fvalue2;
          object2->f_14 = fvalue4;
          if (gt_fpu_mul(fvalue7, gt_fpu_add(gt_fpu_mul(fvalue3, fvalue4), gt_fpu_mul(fvalue2, frame.f_4c[0]))) < 0.0f)
          {
            fvalue4 = gt_fpu_add(gt_fpu_mul(fvalue4, frame.f_4c[0]), gt_fpu_mul(fvalue2, frame.f_50));
            object2->f_18 = gt_fpu_add(gt_fpu_mul(frame.f_4c[0], 0.0f), gt_fpu_mul(fvalue4, frame.f_50));
            object2->f_14 = gt_fpu_add(gt_fpu_mul(fvalue3, 0.0f), gt_fpu_mul(frame.f_4c[0], fvalue4));
          }
          fvalue4 = gt_fpu_add((float) object2->f_1c, gt_fpu_mul(fvalue6, (float) object2->f_28));
          object2->f_1c = fvalue4;
        }
        offset2 = offset2 + 1;
      }
      while (state2 != offset2);
    }
  }
  return;
}


