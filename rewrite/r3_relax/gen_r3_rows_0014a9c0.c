/* GT PSP EBOOT 0x0014a9c0 - leaf helper */
#include "r3_relax.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_0014a9c0(GenObj_r3_rows_arg0_8ee998 *value)
{
  GenFrame_0014a9c0 frame;
  u32 *handle;
  s8 state;
  s32 offset;
  GenObj_r3_rows_0014a9c0_tmp2 *entry;
  GenObj_r3_rows_0014a9c0_tmp3 *entry2;
  void *handle2;
  GenObj_r3_rows_0014a9c0_tmp5 *entry3;
  GenObj_r3_rows_0014a9c0_tmp6 *entry4;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  s32 idx;
  s32 mode;
  fvalue6 = 0;
  entry3 = GT_LOAD_P(GenObj_r3_rows_0014a9c0_tmp5, value->f_8);
  entry4 = GT_LOAD_P(GenObj_r3_rows_0014a9c0_tmp6, value->f_c);
  offset = gen_callee_00154904(value);
  if (offset != 0)
  {
    gen_callee_00154974(value);
    fvalue6 = gen_callee_00154940(value);
  }
  entry2 = 0;
  do
  {
    entry = gen_callee2_00151300(value, entry2);
    handle2 = ((void *) entry2) + 1;
    fvalue = gen_callee_0014a87c(gt_fpu_from_bits(entry3->f_520), fvalue6, entry4, entry2, offset != 0);
    entry->f_10 = fvalue;
    entry2 = handle2;
  }
  while (handle2 != ((void *) 4));
  gen_callee_0014c314(value);
  offset = gen_callee_0014a714();
  if (offset != 0)
  {
    offset = 0;
    fvalue8 = 0.5f;
    do
    {
      entry3 = gen_callee3_00151300(value, offset);
      fvalue2 = (float) gen_callee_0015149c(value);
      state = gen_arru8_004da0e8[entry3->f_e9];
      idx = offset >> 1;
      mode = (s32) gen_callee_0014a714();
      if (mode == 2)
      {
        if (state == '\x01')
        {
          fvalue4 = entry3->f_10;
          fvalue5 = entry3->f_14;
          idx = idx << 2;
        }
        else
          if (entry3->f_70 == 0.0f)
        {
          fvalue4 = entry3->f_14;
          idx = idx << 2;
          fvalue5 = fvalue4;
        }
        else
          if (entry3->f_30 < 0.0f)
        {
          frame.f_6c = gt_fpu_sub(entry3->f_28, 3.1415927f);
          frame.f_70 = fvalue8;
          frame.f_68 = fvalue8;
          fvalue4 = (float) gen_callee_001386a8(&frame.f_68, &frame.f_6c, &frame.f_70, &entry3->f_10);
          idx = idx << 2;
          fvalue5 = entry3->f_14;
        }
        else
        {
          idx = idx << 2;
          fvalue4 = gt_fpu_mul(gt_fpu_add(entry3->f_28, entry3->f_10), fvalue8);
          fvalue5 = entry3->f_14;
        }
        label_1:
        fvalue4 = gt_fpu_sub(fvalue4, fvalue5);

      }
      else
      {
        if (state == '\x01')
        {
          fvalue4 = 0.0f;
          idx = idx << 2;
          fvalue5 = entry3->f_14;
          goto label_1;
        }
        if (entry3->f_70 != 0.0f)
        {
          if (entry3->f_30 < 0.0f)
          {
            frame.f_64 = gt_fpu_sub(entry3->f_28, 3.1415927f);
            fvalue4 = (float) gen_callee_0013860c(&frame.f_64, &entry3->f_10);
            idx = idx << 2;
            fvalue4 = gt_fpu_mul(fvalue4, fvalue8);
            fvalue5 = entry3->f_14;
          }
          else
          {
            idx = idx << 2;
            fvalue4 = gt_fpu_mul(gt_fpu_sub(entry3->f_28, entry3->f_10), fvalue8);
            fvalue5 = entry3->f_14;
          }
          goto label_1;
        }
        fvalue7 = entry3->f_10;
        handle2 = gen_callee_001511b0(value);
        idx = idx * 4;
        fvalue3 = ((float *) (void *) gen_arru8_004eef14)[idx];
        fvalue5 = entry3->f_14;
        fvalue4 = gt_fpu_neg(fvalue3);
        fvalue7 = gt_fpu_sub(fvalue5, gt_fpu_mul(gt_fpu_sub(fvalue7, *((float *) (((void *) (((void *) handle2) + (offset * 4))) + 0x58))), fvalue8));
        if (fvalue7 < fvalue4)
        {
          goto label_1;
        }
        if (fvalue3 < fvalue7)
        {
          fvalue4 = fvalue3;
          goto label_1;
        }
        fvalue4 = gt_fpu_sub(fvalue7, fvalue5);
      }
      fvalue7 = *((float *) ((void *) (gen_arru8_004eef14 + idx)));
      fvalue3 = 1.0f;
      fvalue4 = gt_fpu_sub(gt_fpu_mul(*((float *) ((void *) (gen_arru8_004eef1c + idx))), fvalue4), gt_fpu_mul(*((float *) ((void *) (gen_arru8_004eef24 + idx))), entry3->f_18));
      if (gen_data_004eef10 != 0)
      {
        fvalue3 = gt_fpu_div(gt_fpu_add(entry3->f_58, entry3->f_58), *((float *) ((void *) ((((u8 *) entry4) + idx) + 0x13d8))));
      }
      if (gen_data_004eef10 == 2)
      {
        label_2:
        fvalue4 = gt_fpu_mul(gt_fpu_mul(fvalue4, fvalue3), fvalue2);

      }
      else
      {
        if (gen_data_004eef10 == 3)
        {
          fvalue7 = gt_fpu_mul(fvalue7, fvalue3);
          goto label_2;
        }
        fvalue4 = gt_fpu_mul(fvalue4, fvalue2);
        if (gen_data_004eef10 == 1)
        {
          fvalue7 = gt_fpu_mul(fvalue7, fvalue3);
        }
      }
      fvalue4 = gt_fpu_add(entry3->f_18, fvalue4);
      entry3->f_18 = fvalue4;
      fvalue5 = gt_fpu_add(fvalue5, gt_fpu_mul(fvalue2, fvalue4));
      entry3->f_14 = fvalue5;
      entry2 = gen_callee2_0014a714();
      if (entry2 == ((void *) 2))
      {
        fvalue2 = entry3->f_10;
        if (fvalue7 < gt_fpu_sub(fvalue5, fvalue2))
        {
          entry3->f_18 = 0;
          entry3->f_14 = gt_fpu_add(fvalue7, fvalue2);
        }
        else
          if (gt_fpu_sub(fvalue5, fvalue2) < gt_fpu_neg(fvalue7))
        {
          entry3->f_18 = 0;
          entry3->f_14 = gt_fpu_sub(fvalue2, fvalue7);
        }
      }
      else
        if (fvalue7 < fvalue5)
      {
        entry3->f_14 = fvalue7;
        entry3->f_18 = 0;
      }
      else
        if (fvalue5 < gt_fpu_neg(fvalue7))
      {
        entry3->f_14 = gt_fpu_neg(fvalue7);
        entry3->f_18 = 0;
      }
      offset = offset + 1;
    }
    while (offset != 4);
  }
  if (gen_u8_004da700 != '\0')
  {
    offset = 0;
    do
    {
      entry3 = gen_callee3_00151300(value, offset);
      entry2 = ((void *) entry4) + ((offset >> 1) * 4);
      fvalue4 = entry2->f_13e8;
      fvalue8 = gt_fpu_mul(entry3->f_74, entry2->f_13f0);
      gen_callee_00141ecc(value);
      fvalue2 = (float) gen_callee_001428c0(0, gen_arrs16_004ef614);
      fvalue4 = gt_fpu_add(fvalue4, fvalue2);
      fvalue2 = (float) gen_callee_001428c0(fvalue4, gen_arrs16_004ef630);
      if (0.0f <= fvalue8)
      {
        fvalue8 = gt_fpu_sub(fvalue8, fvalue2);
        if (0.0f <= fvalue8)
          goto label_3;
        fvalue8 = 0.0f;
      }
      else
      {
        fvalue8 = gt_fpu_add(fvalue8, fvalue2);
        if (fvalue8 <= 0.0f)
        {
          label_3:
          if (fvalue8 != 0.0f)
          {
            fvalue2 = (float) gen_callee_001428c0(fvalue4, gen_arrs16_004ef644);
            fvalue2 = gt_fpu_mul(fvalue8, fvalue2);
            fvalue8 = gen_data_004ef5f4;
            if ((fvalue2 <= gen_data_004ef5f4) && ((fvalue8 = fvalue2, fvalue2 < gt_fpu_neg(gen_data_004ef5f4))))
            {
              fvalue8 = gt_fpu_neg(gen_data_004ef5f4);
            }
            if ((offset >> 1) == 1)
            {
              fvalue8 = gt_fpu_neg(fvalue8);
            }
          }

        }
        else
        {
          fvalue8 = 0.0f;
        }
      }
      fvalue2 = (float) gen_callee_0015149c(value);
      offset = offset + 1;
      fvalue8 = gt_fpu_add(entry3->f_f4, gt_fpu_mul(fvalue2, gt_fpu_sub(gt_fpu_mul(gen_data_004ef5f8, gt_fpu_sub(fvalue8, entry3->f_f0)), gt_fpu_mul(gen_data_004ef5fc, entry3->f_f4))));
      entry3->f_f4 = fvalue8;
      fvalue8 = gt_fpu_add(entry3->f_f0, gt_fpu_mul(fvalue2, fvalue8));
      entry3->f_f0 = fvalue8;
      entry3->f_10 = gt_fpu_add(fvalue8, entry3->f_10);
    }
    while (offset != 4);
  }
  offset = 0;
  do
  {
    entry3 = gen_callee3_00151300(value, offset);
    entry2 = gen_callee2_001514a8(value, offset);
    entry = gen_callee2_0014a714();
    if (entry == ((void *) 1))
    {
      entry2->f_8 = gt_fpu_add(entry3->f_10, entry3->f_14);
    }
    else
      if (entry == ((void *) 2))
    {
      entry2->f_8 = entry3->f_14;
    }
    else
    {
      entry2->f_8 = entry3->f_10;
    }
    gen_callee_003458ac(entry3->f_10, entry2, ((void *) entry2) + 4);
    gen_callee2_003458ac(entry2->f_8, ((void *) entry2) + 0xc, ((void *) entry2) + 0x10);
    offset = offset + 1;
    entry2->f_14 = entry4->f_30;
    handle = ((void *) entry4) + 0x40;
    entry4 = ((void *) entry4) + 4;
    entry2->f_18 = *handle;
    entry3->f_24 = 0;
    if (entry3->f_70 != 0.0f)
    {
      frame.f_60[0] = entry2->f_8;
      if (entry3->f_30 < 0.0f)
      {
        frame.f_60[0] = gt_fpu_add(frame.f_60[0], 3.1415927f);
      }
      frame.f_60[0] = (float) gen_callee_0013860c(frame.f_60, ((void *) entry3) + 0x28);
      entry3->f_24 = frame.f_60[0];
    }
  }
  while (offset != 4);
  offset = 0;
  do
  {
    entry3 = gen_callee3_00151300(value, offset);
    entry4 = gen_callee2_001514a8(value, offset);
    offset = offset + 1;
    fvalue8 = gt_fpu_add(gt_fpu_mul(entry4->f_c, entry3->f_34), entry3->f_2c);
    fvalue2 = gt_fpu_sub(entry3->f_30, gt_fpu_mul(entry3->f_34, entry4->f_10));
    entry3->f_44 = fvalue8;
    entry3->f_48 = fvalue2;
    fvalue6 = gen_callee_00345d7c(gt_fpu_add(gt_fpu_mul(fvalue8, fvalue8), gt_fpu_mul(fvalue2, fvalue2)));
    entry3->f_40 = fvalue6;
  }
  while (offset != 4);
  return;
}

