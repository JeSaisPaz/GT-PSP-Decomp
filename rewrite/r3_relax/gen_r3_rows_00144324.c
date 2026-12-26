/* GT PSP EBOOT 0x00144324 - leaf helper */
#include "r3_relax.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_00144324(GenObj_r3_rows_arg0_108d1e *value)
{
  GenFrame_00144324 frame;
  s8 state;
  s16 word;
  GenObj_r3_rows_00144324_tmp *entry;
  GenObj_r3_rows_00144324_tmp2 *entry2;
  GenObj_r3_rows_00144324_tmp3 *entry3;
  float *handle;
  float *handle2;
  GenObj_r3_rows_00144324_tmp4 *entry4;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  float fvalue10;
  float fvalue11;
  float fvalue12;
  s32 idx;
  s32 next;
  entry4 = GT_LOAD_P(GenObj_r3_rows_00144324_tmp4, value->f_8);
  entry = GT_LOAD_P(GenObj_r3_rows_00144324_tmp, value->f_c);
  fvalue = (float) gen_callee2_0015149c(value);
  entry4->f_5f4 = 0;
  fvalue6 = gt_fpu_from_bits(entry4->f_534);
  if (entry4->f_5f9 == '\x03')
  {
    fvalue6 = gt_fpu_from_bits(entry4->f_530);
  }
  fvalue2 = (float) gen_callee_00145128(fvalue6, value);
  word = entry4->f_58e;
  fvalue7 = gen_data_004eeef4;
  fvalue3 = (float) gen_callee_00143e60(value);
  fvalue7 = gt_fpu_div(gt_fpu_div(gt_fpu_mul(gt_fpu_add(gt_fpu_mul(gt_fpu_mul(fvalue2, gt_fpu_cvt_s_w((s32) word)), 0.00010479058f), gt_fpu_mul(fvalue3, gen_data_004eeea4)), fvalue7), gt_fpu_sub(1.0f, fvalue7)), gt_fpu_add(gen_data_004eeea8, gen_data_004eeea8));
  if (1.0f < fvalue7)
  {
    fvalue7 = 1.0f;
  }
  else
    if (fvalue7 < (-1.0f))
  {
    fvalue7 = -1.0f;
  }
  fvalue9 = (float) gen_callee_00143ba4(value);
  fvalue10 = gt_fpu_add(fvalue9, gt_fpu_mul(gt_fpu_sub(1.0f, fvalue9), gen_data_004eeef0));
  if (fvalue10 < fvalue7)
  {
    fvalue7 = fvalue10;
  }
  fvalue11 = 0.0010006763f;
  idx = 0;
  do
  {
    entry2 = gen_callee3_00151300(value, idx);
    fvalue3 = entry2->f_34;
    next = idx + 1;
    if (fvalue3 < 0.0f)
    {
      fvalue3 = gt_fpu_neg(fvalue3);
    }
    frame.f_60[idx] = fvalue3 < 0.2777778f;
    entry3 = gen_callee3_00151300(value, idx);
    fvalue4 = entry3->f_98;
    if (fvalue4 < 0.0f)
    {
      fvalue4 = gt_fpu_neg(fvalue4);
    }
    fvalue3 = gt_fpu_mul(gt_fpu_mul(fvalue3, fvalue4), fvalue11);
    if (gen_data_004eeeec < fvalue3)
    {
      fvalue3 = gen_data_004eeeec;
    }
    gen_callee_00143c74(gt_fpu_mul(fvalue3, fvalue), value);
    idx = next;
  }
  while (idx != 2);
  fvalue12 = gt_fpu_div(gt_fpu_mul(gt_fpu_mul(gt_fpu_mul(entry->f_318, 6.2831855f), 9.8f), 716.2f), 44.129997f);
  frame.f_5c[2] = fvalue7;
  frame.f_5c[3] = fvalue7;
  if (0.0f < fvalue7)
  {
    fvalue8 = gen_data_004eeee8 * gen_data_004eeee4;
    fvalue3 = (float) gen_callee_001441fc(value);
    fvalue3 = gt_fpu_mul(fvalue3, gen_data_004eeee0);
    fvalue4 = (float) gen_callee_001524d8(value);
    fvalue3 = gt_fpu_sub(fvalue3, gt_fpu_mul(fvalue4, gen_data_004eeedc));
    if (0.0f < fvalue3)
    {
      if (0.0f <= gt_fpu_sub(fvalue3, gen_data_004eeed8))
      {
        fvalue4 = gt_fpu_mul(gt_fpu_sub(fvalue3, gen_data_004eeed8), 0.5f);
        fvalue3 = gt_fpu_mul(fvalue7, gt_fpu_add(fvalue4, 1.0f));
        frame.f_5c[2] = gt_fpu_mul(fvalue7, gt_fpu_sub(1.0f, fvalue4));
        frame.f_5c[3] = fvalue3;
        if (1.0f < fvalue3)
        {
          frame.f_5c[3] = 1.0f;
          frame.f_5c[2] = gt_fpu_sub(frame.f_5c[2], gt_fpu_sub(fvalue3, 1.0f));
        }
        if (frame.f_5c[2] < (-1.0f))
        {
          frame.f_5c[2] = -1.0f;
        }
      }
    }
    else
      if ((fvalue3 < 0.0f) && (gt_fpu_add(fvalue3, gen_data_004eeed8) <= 0.0f))
    {
      fvalue4 = gt_fpu_mul(gt_fpu_add(fvalue3, gen_data_004eeed8), 0.5f);
      fvalue3 = gt_fpu_mul(fvalue7, gt_fpu_sub(1.0f, fvalue4));
      frame.f_5c[3] = gt_fpu_mul(fvalue7, gt_fpu_add(fvalue4, 1.0f));
      frame.f_5c[2] = fvalue3;
      if (1.0f < fvalue3)
      {
        frame.f_5c[2] = 1.0f;
        frame.f_5c[3] = gt_fpu_sub(frame.f_5c[3], gt_fpu_sub(fvalue3, 1.0f));
      }
      if (frame.f_5c[3] < (-1.0f))
      {
        frame.f_5c[3] = -1.0f;
      }
    }
    fvalue3 = gt_fpu_neg(fvalue8);
    fvalue7 = 0.0f;
    idx = 0;
    handle2 = frame.f_5c;
    handle = frame.f_5c + 2;
    do
    {
      state = frame.f_60[idx];
      *handle2 = 0.0f;
      if (state == '\0')
      {
        entry3 = gen_callee3_00151300(value, idx);
        fvalue5 = entry3->f_34;
        fvalue4 = gt_fpu_mul(*handle, gt_fpu_div(gt_fpu_mul(fvalue12, gen_data_004eeea8), fvalue5));
        *handle = fvalue4;
        if (fvalue5 < fvalue7)
        {
          fvalue4 = gt_fpu_neg(fvalue4);
          *handle = fvalue4;
        }
        if (fvalue8 < fvalue4)
        {
          *handle = fvalue8;
          fvalue4 = fvalue8;
        }
        else
          if (fvalue4 < fvalue3)
        {
          *handle = fvalue3;
          fvalue4 = fvalue3;
        }
        fvalue4 = gt_fpu_div(gt_fpu_mul(fvalue5, fvalue4), fvalue12);
        *handle2 = fvalue4;
        if (fvalue5 < fvalue7)
        {
          *handle2 = gt_fpu_neg(fvalue4);
        }
      }
      else
        if (entry4->f_538 == 0.0f)
      {
        *handle2 = 0.0f;
        *handle = fvalue8;
      }
      idx = idx + 1;
      handle2 = handle2 + 1;
      handle = handle + 1;
    }
    while (idx != 2);
    fvalue = gt_fpu_mul(fvalue, gt_fpu_add(frame.f_5c[0], frame.f_5c[1]));
    if (0.0f < fvalue)
    {
      fvalue7 = (float) gen_callee_00143c04(fvalue, value);
      fvalue7 = gt_fpu_div(fvalue7, fvalue);
      frame.f_5c[3] = gt_fpu_mul(fvalue7, frame.f_5c[3]);
      frame.f_5c[0] = gt_fpu_mul(frame.f_5c[0], fvalue7);
      frame.f_5c[2] = gt_fpu_mul(fvalue7, frame.f_5c[2]);
      frame.f_5c[1] = gt_fpu_mul(fvalue7, frame.f_5c[1]);
    }
    fvalue = 0.0f;
    if (0.0f < frame.f_5c[0])
    {
      fvalue = gt_fpu_add(frame.f_5c[0], 0.0f);
    }
    if (0.0f < frame.f_5c[1])
    {
      fvalue = gt_fpu_add(fvalue, frame.f_5c[1]);
    }
    entry4->f_5f4 = gt_fpu_div(fvalue, gen_data_004eeea8);
    if (entry4->f_5f8 == '\0')
    {
      frame.f_5c[2] = gt_fpu_neg(frame.f_5c[2]);
      frame.f_5c[3] = gt_fpu_neg(frame.f_5c[3]);
    }
    entry = gen_callee3_00151300(value, 0);
    entry->f_9c = gt_fpu_add(entry->f_9c, frame.f_5c[2]);
    entry = gen_callee3_00151300(value, 1);
    entry->f_9c = gt_fpu_add(entry->f_9c, frame.f_5c[3]);
  }
  else
  {
    fvalue4 = gen_data_004eeee8 * gen_data_004eeed4;
    fvalue = (float) gen_callee_001441fc(value);
    fvalue = gt_fpu_mul(fvalue, gen_data_004eeed0);
    fvalue3 = (float) gen_callee_001524d8(value);
    fvalue = gt_fpu_sub(fvalue, gt_fpu_mul(fvalue3, gen_data_004eeecc));
    if (0.0f < fvalue)
    {
      if (0.0f <= gt_fpu_sub(fvalue, gen_data_004eeec8))
      {
        fvalue3 = gt_fpu_mul(gt_fpu_sub(fvalue, gen_data_004eeec8), 0.5f);
        fvalue = gt_fpu_mul(fvalue7, gt_fpu_add(fvalue3, 1.0f));
        frame.f_5c[3] = gt_fpu_mul(fvalue7, gt_fpu_sub(1.0f, fvalue3));
        frame.f_5c[2] = fvalue;
        if (fvalue < (-1.0f))
        {
          frame.f_5c[2] = -1.0f;
          frame.f_5c[3] = gt_fpu_sub(frame.f_5c[3], gt_fpu_add(fvalue, 1.0f));
        }
        if (0.0f < frame.f_5c[3])
        {
          frame.f_5c[3] = 0.0f;
        }
      }
    }
    else
      if ((fvalue < 0.0f) && (gt_fpu_add(fvalue, gen_data_004eeec8) <= 0.0f))
    {
      fvalue3 = gt_fpu_mul(gt_fpu_add(fvalue, gen_data_004eeec8), 0.5f);
      fvalue = gt_fpu_mul(fvalue7, gt_fpu_sub(1.0f, fvalue3));
      frame.f_5c[2] = gt_fpu_mul(fvalue7, gt_fpu_add(fvalue3, 1.0f));
      frame.f_5c[3] = fvalue;
      if (fvalue < (-1.0f))
      {
        frame.f_5c[3] = -1.0f;
        frame.f_5c[2] = gt_fpu_sub(frame.f_5c[2], gt_fpu_add(fvalue, 1.0f));
      }
      if (0.0f < frame.f_5c[2])
      {
        frame.f_5c[2] = 0.0f;
      }
    }
    fvalue = 0.0f;
    handle = frame.f_5c + 2;
    idx = 0;
    do
    {
      fvalue7 = *handle;
      handle = handle + 1;
      if (frame.f_60[idx] == '\0')
      {
        entry3 = gen_callee3_00151300(value, idx);
        fvalue3 = gt_fpu_mul(fvalue7, gt_fpu_div(gt_fpu_mul(fvalue12, gen_data_004eeea8), entry3->f_34));
        fvalue7 = gt_fpu_neg(fvalue4);
        if (entry3->f_34 < fvalue)
        {
          fvalue3 = gt_fpu_neg(fvalue3);
        }
        if (fvalue7 <= fvalue3)
        {
          fvalue7 = fvalue4;
          if (fvalue3 <= fvalue4)
          {
            fvalue7 = fvalue3;
          }
          goto label_1;
        }
        state = entry4->f_5f8;
      }
      else
      {
        label_1:
        state = entry4->f_5f8;

      }
      next = idx + 1;
      if (state == '\0')
      {
        fvalue7 = gt_fpu_neg(fvalue7);
      }
      entry = gen_callee3_00151300(value, idx);
      entry->f_9c = gt_fpu_add(fvalue7, entry->f_9c);
      idx = next;
    }
    while (next != 2);
  }
  return;
}


