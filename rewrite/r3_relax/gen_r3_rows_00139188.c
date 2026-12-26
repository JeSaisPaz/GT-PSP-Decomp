/* GT PSP EBOOT 0x00139188 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_00139188(GenObj_r3_rows_arg0_a40a42 *object)
{
  GenFrame_00139188 frame;
  s8 state;
  u8 state2;
  u8 word;
  float fvalue;
  GenObj_r3_rows_00139188_tmp *entry;
  GenObj_r3_rows_00139188_tmp2 *entry2;
  GenObj_r3_rows_00139188_fval *entry3;
  u32 state3;
  GenObj_r3_rows_00139188_tmp4 *entry4;
  u32 word2;
  u32 word3;
  s32 offset;
  u8 *base;
  s32 wheel;
  GenObj_r3_rows_00139188_tmp8 *entry5;
  s8 offset2;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  float fvalue8;
  float fvalue9;
  entry5 = GT_LOAD_P(GenObj_r3_rows_00139188_tmp8, object->f_8);
  entry5->f_698 = 0;
  word = 0x7c < entry5->f_1;
  entry = gen_callee_001517bc(object);
  offset = 0;
  if (entry == 0)
  {
    frame.f_70 = 0;
    offset2 = '\0';
    do
    {
      entry = gen_callee3_00151300(object, offset);
      entry2 = gen_callee_00138780(object, offset);
      entry->f_ed = 0;
      offset = offset + 1;
      if (entry2->f_2c == '\0')
      {
        offset2 = offset2 + (entry2->f_2f & 1);
        entry2 = gen_callee_00150670(entry2);
        if (entry2 != 0)
        {
          frame.f_70 = frame.f_70 + 1;
          entry->f_ed = 1;
        }
      }
    }
    while (offset != 4);
    fvalue9 = 0.0f;
    wheel = 0;
    fvalue8 = 0.0f;
    base = GT_LOAD_P(u8, object->f_0) + 0xe4;
    do
    {
      entry2 = gen_callee3_00151300(object, wheel);
      entry3 = gen_callee_00138780(object, wheel);
      fvalue7 = entry2->f_c4;
      if (entry3->f_2c == '\0')
      {
        state2 = entry2->f_e9_u8;
        fvalue4 = entry3->f_c;
        state3 = gen_callee_00150618(entry3);
        entry2->f_e9 = (s8) state3;
        if ((state2 == state3) && ((entry4 = gen_callee_00150688(entry3, (u32) state2), entry4 != 0)))
        {
          entry2->f_ec = 1;
        }
        else
        {
          entry2->f_ec = 0;
        }
        entry2->f_bc = fvalue4;
        fvalue4 = 0.0f;
        entry2->f_ea = entry3->f_2e;
        entry4 = (void *) (base + (((u32) entry2->f_e9_u8) * 4));
        entry2->f_eb = entry3->f_2f;
        fvalue2 = entry4->f_1a8;
        if (fvalue2 == 0.0f)
        {
          entry2->f_c4 = 0;
        }
        else
        {
          fvalue3 = entry4->f_208;
          fvalue6 = entry3->f_8;
          state = *((s8 *) ((base + ((u32) entry2->f_e9_u8)) + 0x280));
          fvalue5 = (float) gen_callee_00345cc8(gt_fpu_mul(entry3->f_0, fvalue3));
          fvalue3 = (float) gen_callee_003459b8(gt_fpu_mul(fvalue6, fvalue3));
          fvalue5 = gt_fpu_add(fvalue5, fvalue3);
          if ((state == '\x01') && ((fvalue = fvalue5 < fvalue4, fvalue5 = gt_fpu_mul(fvalue5, fvalue5), fvalue)))
          {
            fvalue5 = gt_fpu_neg(fvalue5);
          }
          fvalue5 = gt_fpu_sub(fvalue5, 2.0f);
          if ((entry2->f_ed != '\0') && (frame.f_70 != 4))
          {
            fvalue5 = gt_fpu_mul(fvalue5, 0.5f);
          }
          if ((*((s8 *) ((base + ((u32) entry2->f_e9_u8)) + 0x268))) != '\0')
          {
            fvalue5 = gt_fpu_mul(fvalue5, entry2->f_4c);
          }
          entry2->f_c4 = gt_fpu_mul(fvalue5, fvalue2);
        }
      }
      else
      {
        entry2->f_c4 = 0;
        entry2->f_ec = 0;
      }
      if (word)
      {
        fvalue4 = GT_LOAD_P(GenObj_r3_rows_00139188_axles, object->f_c)->values_60[wheel >> 1];
        fvalue9 = gt_fpu_add(fvalue9, fvalue4);
        if ((entry2->f_54 <= 0.0f) || (1 < ((u8) (entry2->f_e9 - 3U))))
        {
          fvalue4 = 0.0f;
          if (fvalue7 < 0.0f)
          {
            entry2->f_c0 = fvalue7;
          }
          fvalue7 = entry2->f_c0;
          if (0.0f <= fvalue7)
            goto label_1;
          fvalue2 = (float) gen_callee_0015149c(object);
          fvalue7 = gt_fpu_add(fvalue7, gt_fpu_mul(fvalue2, 0.5f));
          entry2->f_c0 = fvalue7;
          if (fvalue4 < fvalue7)
          {
            entry2->f_c0 = fvalue4;
            fvalue7 = fvalue4;
          }
        }
        else
        {
          if (2.777778f < entry2->f_40)
          {
            fvalue7 = gt_fpu_div(gt_fpu_mul(gt_fpu_sub(entry2->f_40, 2.777778f), 0.5f), 5.555556f);
            if (0.5f < fvalue7)
            {
              fvalue7 = 0.5f;
            }
            fvalue5 = entry2->f_c0;
            fvalue2 = (float) gen_callee_0015149c(object);
            fvalue5 = gt_fpu_sub(fvalue5, gt_fpu_mul(fvalue7, fvalue2));
            entry2->f_c0 = fvalue5;
            if (fvalue5 < gt_fpu_neg(fvalue4))
            {
              entry2->f_c0 = gt_fpu_neg(fvalue4);
            }
          }
          else
          {
            fvalue7 = entry2->f_34;
            if (fvalue7 < 0.0f)
            {
              fvalue7 = gt_fpu_neg(fvalue7);
            }
            fvalue7 = gt_fpu_mul(fvalue7, 0.108f);
            if (0.3f < fvalue7)
            {
              fvalue7 = 0.3f;
            }
            fvalue2 = entry2->f_c0;
            fvalue4 = (float) gen_callee_0015149c(object);
            fvalue2 = gt_fpu_add(fvalue2, gt_fpu_mul(fvalue7, fvalue4));
            entry2->f_c0 = fvalue2;
            if (0.0f < fvalue2)
            {
              entry2->f_c0 = 0;
            }
          }
          fvalue7 = entry2->f_c0;
          if (fvalue7 < entry2->f_c4)
          {
            fvalue8 = gt_fpu_add(fvalue8, gt_fpu_sub(entry2->f_c4, fvalue7));
          }
        }
        if ((fvalue7 < 0.0f) && (fvalue7 < entry2->f_c4))
        {
          entry2->f_c4 = fvalue7;
        }
      }
      label_1:
      wheel = wheel + 1;

    }
    while (wheel != 4);
    if (word && (0.0f < fvalue8))
    {
      fvalue8 = gt_fpu_div(fvalue8, fvalue9);
      if (fvalue8 <= 1.0f)
      {
        fvalue9 = 0.0f;
        if (0.0f <= fvalue8)
        {
          fvalue9 = gt_fpu_mul(fvalue8, fvalue8);
        }
        entry5->f_698 = fvalue9;
      }
      else
      {
        entry5->f_698 = 1.0f;
      }
    }
    entry = gen_callee_00138780(object, 0);
    word2 = entry->f_30;
    word3 = entry->f_34;
    entry5->f_c = entry5->f_c & 0xef;
    entry5->f_69d = (s8) frame.f_70;
    entry5->f_690 = word2;
    entry5->f_694 = word3;
    entry5->f_69e = offset2;
  }
  else
  {
    entry = gen_callee_00138780(object, 0);
    if (entry->f_2c == '\0')
    {
      word2 = entry->f_34;
      entry5->f_690 = entry->f_30;
      entry5->f_694 = word2;
    }
  }
  return;
}

