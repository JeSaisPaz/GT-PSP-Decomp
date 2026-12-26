/* GT PSP EBOOT 0x0014615c - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_0014615c(GenObj_r3_rows_arg0_b3048a *value)
{
  u8 state;
  s8 state2;
  GenObj_r3_rows_0014615c_tmp *entry;
  GenObj_r3_rows_0014615c_tmp2 *entry2;
  GenObj_r3_rows_0014615c_fval *entry3;
  s32 offset;
  GenObj_r3_rows_0014615c_tmp4 *entry4;
  float fvalue;
  u32 word;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  float fvalue7;
  offset = 0;
  fvalue7 = 0.017361112f;
  fvalue6 = 0.0f;
  entry4 = GT_LOAD_P(GenObj_r3_rows_0014615c_tmp4, value->f_c);
  do
  {
    entry = gen_callee2_00151300(value, offset);
    entry2 = gen_callee2_0013e68c(entry4, offset, entry->f_e9);
    entry3 = gen_callee2_001514a8(value, offset);
    fvalue = entry3->f_0;
    fvalue2 = entry3->f_4;
    entry->f_51_u8 = 0;
    fvalue4 = entry->f_34;
    fvalue = gt_fpu_sub(gt_fpu_mul(fvalue2, entry->f_30), gt_fpu_mul(fvalue, entry->f_2c));
    if (entry2->f_250 == '\0')
    {
      if ((fvalue4 <= (-0.017361112f)) || (fvalue7 <= fvalue4))
      {
        if (fvalue6 < fvalue4)
        {
          fvalue5 = gt_fpu_sub(fvalue, fvalue4);
          if (fvalue <= fvalue4)
          {
            fvalue2 = (float) gen_callee_00145b04(1, entry->f_30);
            entry->f_52 = 1;
            fvalue5 = gt_fpu_div(gt_fpu_mul(fvalue5, fvalue2), fvalue4);
            entry->f_51_u8 = 1;
          }
          else
          {
            fvalue2 = (float) gen_callee_00145b04(0, entry->f_30);
            if ((fvalue7 <= fvalue) || ((fvalue5 = 0.0f, fvalue <= (-0.017361112f))))
            {
              fvalue5 = gt_fpu_div(gt_fpu_mul(fvalue2, gt_fpu_sub(fvalue, fvalue4)), fvalue);
            }
            entry->f_52 = 0xff;
            entry->f_51_u8 = 0xff;
          }
        }
        else
        {
          fvalue5 = gt_fpu_sub(fvalue, fvalue4);
          if (fvalue < fvalue4)
          {
            fvalue2 = (float) gen_callee_00145b04(0, entry->f_30);
            if ((fvalue7 <= fvalue) || ((fvalue5 = 0.0f, fvalue <= (-0.017361112f))))
            {
              fvalue5 = gt_fpu_div(gt_fpu_mul(fvalue2, gt_fpu_sub(fvalue, fvalue4)), fvalue);
            }
            entry->f_52 = 1;
            goto label_1;
          }
          fvalue2 = (float) gen_callee_00145b04(1, entry->f_30);
          entry->f_52 = 0xff;
          fvalue5 = gt_fpu_div(gt_fpu_mul(fvalue5, fvalue2), fvalue4);
          entry->f_51_u8 = 1;
        }
      }
      else
      {
        fvalue2 = (float) gen_callee_00145b04(0, entry->f_30);
        if (fvalue4 < fvalue)
        {
          fvalue5 = 1.0f;
          entry->f_52 = 0xff;
        }
        else
          if (fvalue < fvalue4)
        {
          fvalue5 = 1.0f;
          entry->f_52 = 1;
        }
        else
        {
          fvalue5 = 0.0f;
          entry->f_52 = 0;
        }
        label_1:
        entry->f_51_u8 = 0xff;

      }
      fvalue3 = 1.0f;
      entry->f_38 = fvalue2;
      if ((1.0f < fvalue5) || ((fvalue3 = -1.0f, fvalue5 < (-1.0f))))
      {
        state2 = entry->f_51;
        fvalue5 = fvalue3;
      }
      else
      {
        state2 = entry->f_51;
      }
      if (state2 == '\0')
      {
        fvalue5 = 0.0f;
        label_2:
        entry->f_3c = fvalue5;

      }
      else
      {
        if (state2 < '\0')
        {
          state = gen_u8_004da608;
        }
        else
        {
          fvalue = fvalue4;
          state = gen_u8_004da609;
        }
        if (state == 0)
        {
          entry->f_3c = fvalue5;
        }
        else
        {
          if (fvalue < fvalue6)
          {
            fvalue = gt_fpu_neg(fvalue);
          }
          if (fvalue < gt_fpu_mul((float) state, 0.2777778f))
          {
            fvalue5 = gt_fpu_mul(fvalue5, gt_fpu_div(fvalue, gt_fpu_mul((float) state, 0.2777778f)));
            goto label_2;
          }
          entry->f_3c = fvalue5;
        }
      }
    }
    else
    {
      fvalue2 = gt_fpu_sub(fvalue, fvalue4);
      if (fvalue6 <= fvalue4)
      {
        if (fvalue <= fvalue4)
        {
          entry->f_52 = 1;
          entry->f_51_u8 = 1;
        }
        else
        {
          entry->f_52 = 0xff;
          entry->f_51_u8 = 0xff;
        }
      }
      else
      {
        fvalue2 = gt_fpu_neg(fvalue2);
        if (fvalue4 <= fvalue)
        {
          entry->f_52 = 0xff;
          entry->f_51_u8 = 1;
        }
        else
        {
          entry->f_52 = 1;
          entry->f_51_u8 = 0xff;
        }
      }
      word = 0x3f800000;
      fvalue2 = gt_fpu_mul(fvalue2, entry4->f_1348);
      entry->f_38_u32 = 0x3f800000;
      if ((1.0f < fvalue2) || ((word = 0xbf800000, fvalue2 < (-1.0f))))
      {
        entry->f_3c_u32 = word;
      }
      else
      {
        entry->f_3c = fvalue2;
      }
    }
    offset = offset + 1;
    if (offset == 4)
    {
      return;
    }
  }
  while (1);
}

