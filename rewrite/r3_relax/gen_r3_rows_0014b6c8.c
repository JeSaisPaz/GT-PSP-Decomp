/* GT PSP EBOOT 0x0014b6c8 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_0014b6c8(GenObj_r3_rows_arg0_7397f3 *value)
{
  GenFrame_0014b6c8 frame;
  u8 word;
  GenObj_r3_rows_0014b6c8_tmp *entry;
  float *handle;
  GenObj_r3_rows_0014b6c8_tmp2 *entry2;
  GenObj_r3_rows_0014b6c8_tmp3 *entry3;
  GenObj_r3_rows_0014b6c8_tmp4 *entry4;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  s32 idx;
  entry3 = GT_LOAD_P(GenObj_r3_rows_0014b6c8_tmp3, value->f_8);
  frame.f_50 = 0.0f;
  frame.f_4c[0] = 0.0f;
  entry4 = GT_LOAD_P(GenObj_r3_rows_0014b6c8_tmp4, value->f_c);
  if ((entry3->f_3 == '\x02') || ((word = 0, entry3->f_e != '\0')))
  {
    word = 1;
  }
  if (entry3->f_6c4 <= 0.0f)
    goto label_1;
  fvalue = 0.0f;
  entry2 = 0;
  do
  {
    entry = gen_callee2_00151300(value, entry2);
    handle = gen_callee_0013e68c(entry4, entry2, entry->f_e9);
    entry2 = ((void *) entry2) + 1;
    fvalue = gt_fpu_add(fvalue, *handle);
  }
  while (entry2 != ((void *) 4));
  entry2 = gen_callee_00157744(value, &frame.f_50, frame.f_4c);
  if (entry2 != 0)
    goto label_1;
  if (word)
  {
    if (gen_u8_004da6b5 == '\0')
    {
      fvalue2 = entry3->f_520;
      label_2:
      fvalue5 = entry3->f_6f8;

      fvalue4 = 0.0f;
      fvalue6 = entry3->f_6e0;
      if (0.0f <= gt_fpu_mul(fvalue2, fvalue5))
      {
        if (fvalue2 < 0.0f)
        {
          fvalue2 = gt_fpu_neg(fvalue2);
          fvalue5 = gt_fpu_neg(fvalue5);
          fvalue6 = gt_fpu_neg(fvalue6);
        }
        fvalue3 = entry3->f_6c4;
        fvalue2 = (float) gen_callee_00345cc8(fvalue2);
        fvalue2 = gt_fpu_div(gt_fpu_mul(fvalue3, fvalue2), entry4->f_18);
        if (fvalue4 < fvalue2)
        {
          fvalue3 = entry3->f_6b8;
          if (fvalue3 < fvalue4)
          {
            fvalue3 = gt_fpu_neg(fvalue3);
          }
          if (0.2f < gt_fpu_div(fvalue3, fvalue))
          {
            if (fvalue4 < gt_fpu_mul(fvalue5, fvalue6))
            {
              fvalue5 = gt_fpu_add(fvalue5, gt_fpu_mul(fvalue6, 0.5f));
            }
            if (fvalue5 < fvalue2)
            {
              frame.f_50 = gt_fpu_sub(1.0f, gt_fpu_div(fvalue5, fvalue2));
            }
          }
        }
        if (word)
        {
          fvalue2 = entry3->f_6c4;
        }
        else
        {
          entry4 = gen_callee_0015141c(value);
          if (entry4 == 0)
          {
            fvalue2 = entry3->f_6c4;
          }
          else
          {
            if (gen_u8_004da688 != '\0')
            {
              frame.f_50 = gt_fpu_mul(frame.f_50, gen_data_004eef8c);
              if (1.0f < frame.f_50)
              {
                frame.f_50 = 1.0f;
              }
              goto label_3;
            }
            fvalue2 = entry3->f_6c4;
          }
        }
      }
      else
      {
        label_3:
        fvalue2 = entry3->f_6c4;

      }
      fvalue2 = (float) gen_callee_00345d7c(gt_fpu_add(gt_fpu_mul(fvalue2, fvalue2), gt_fpu_mul(entry3->f_6c8, entry3->f_6c8)));
      if (6.9444447f <= fvalue2)
      {
        if (word)
        {
          fvalue4 = entry3->f_6b8;
          fvalue2 = gt_fpu_mul(fvalue2, entry3->f_6f8);
          if (gt_fpu_mul(fvalue2, fvalue4) < 0.0f)
          {
            if (fvalue2 < 0.0f)
            {
              fvalue2 = gt_fpu_neg(fvalue2);
            }
            if (fvalue4 < 0.0f)
            {
              fvalue4 = gt_fpu_neg(fvalue4);
            }
            fvalue2 = gt_fpu_sub(fvalue2, fvalue4);
            fvalue4 = 0.0f;
            if (0.0f <= fvalue2)
            {
              fvalue4 = gt_fpu_add(fvalue2, fvalue2);
            }
            frame.f_4c[0] = gt_fpu_div(fvalue4, fvalue);
          }
        }
        else
        {
          fvalue = 0.0f;
          idx = 0;
          while (1)
          {
            idx = idx + 1;
            if (idx == 4)
              break;
            if (1 < idx)
            {
              entry2 = gen_callee3_00151300(value, idx);
              fvalue4 = entry2->f_24;
              if (fvalue4 < fvalue)
              {
                fvalue4 = gt_fpu_neg(fvalue4);
              }
              if (frame.f_4c[0] < fvalue4)
              {
                frame.f_4c[0] = fvalue4;
              }
            }
          }

          fvalue2 = gt_fpu_mul(fvalue2, 0.018f);
          if (1.0f < fvalue2)
          {
            fvalue2 = 1.0f;
          }
          fvalue = gt_fpu_add(gt_fpu_mul((float) gen_u8_004da631, 0.017453292f), gt_fpu_mul(fvalue2, gt_fpu_sub(gt_fpu_mul((float) gen_u8_004da632, 0.017453292f), gt_fpu_mul((float) gen_u8_004da631, 0.017453292f))));
          if (fvalue <= frame.f_4c[0])
          {
            frame.f_4c[0] = gt_fpu_div(gt_fpu_mul(gt_fpu_add(gt_fpu_mul((float) gen_u8_004da633, 0.1f), gt_fpu_mul(fvalue2, gt_fpu_sub(gt_fpu_mul((float) gen_u8_004da634, 0.1f), gt_fpu_mul((float) gen_u8_004da633, 0.1f)))), gt_fpu_sub(frame.f_4c[0], fvalue)), gt_fpu_sub(1.5707964f, fvalue));
            entry4 = gen_callee_0015141c(value);
            if ((entry4 != 0) && (gen_u8_004da689 != '\0'))
            {
              frame.f_4c[0] = gt_fpu_mul(frame.f_4c[0], gen_data_004eef88);
            }
            if (1.0f < frame.f_4c[0])
            {
              frame.f_4c[0] = 1.0f;
            }
          }
        }
      }
      goto label_1;
    }
    fvalue = entry3->f_564;
  }
  else
    if (gen_u8_004da6b4 == '\0')
  {
    if (entry4->f_270 != '\v')
    {
      fvalue2 = entry3->f_520;
      goto label_2;
    }
    fvalue = entry3->f_564;
  }
  else
  {
    fvalue = entry3->f_564;
  }
  if (1.0f < fvalue)
  {
    frame.f_4c[0] = gt_fpu_sub(fvalue, 1.0f);
    if (1.0f < gt_fpu_sub(fvalue, 1.0f))
    {
      frame.f_4c[0] = 1.0f;
    }
  }
  else
  {
    frame.f_50 = gt_fpu_sub(1.0f, fvalue);
  }
  label_1:
  fvalue = (float) gen_callee_0015149c(value);

  if (gen_u8_004da68a != '\0')
  {
    fvalue2 = gt_fpu_add(entry3->f_554, gt_fpu_mul(fvalue, gt_fpu_add(gt_fpu_mul(gt_fpu_sub(frame.f_50, entry3->f_550), 500.0f), gt_fpu_mul(entry3->f_554, -20.0f))));
    entry3->f_554 = fvalue2;
    frame.f_50 = gt_fpu_add(entry3->f_550, gt_fpu_mul(fvalue, fvalue2));
  }
  if (gen_u8_004da68b != '\0')
  {
    fvalue2 = gt_fpu_add(entry3->f_55c, gt_fpu_mul(fvalue, gt_fpu_add(gt_fpu_mul(gt_fpu_sub(frame.f_4c[0], entry3->f_558), 500.0f), gt_fpu_mul(entry3->f_55c, -20.0f))));
    entry3->f_55c = fvalue2;
    frame.f_4c[0] = gt_fpu_add(entry3->f_558, gt_fpu_mul(fvalue, fvalue2));
  }
  entry3->f_550 = frame.f_50;
  entry3->f_731 = 0;
  entry3->f_558 = frame.f_4c[0];
  entry3->f_730 = 0;
  gen_callee_0014bca8(value);
  if (entry3->f_3 == '\0')
  {
    if ((entry3->f_e == '\0') || (entry3->f_d != '\0'))
    {
      gen_callee_0014b5d0(value);
      return;
    }
  }
  else
    if (entry3->f_3 != '\x02')
  {
    return;
  }
  gen_callee_0014b63c(value);
  entry3->f_730 = 0;
  entry3->f_731 = 0;
  return;
}

