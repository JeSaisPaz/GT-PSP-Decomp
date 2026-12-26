/* GT PSP EBOOT 0x0014e5ec - leaf helper */
#include "r3_gen_rows.h"
#include "../include/gt_fpu.h"

void gen_r3_rows_0014e5ec(GenObj_r3_rows_arg0_ced0c0 *value, s32 value2, u32 value3_word, u32 value4_word)
{
  u8 value3 = (u8) value3_word;
  u8 value4 = (u8) value4_word;
  s8 state;
  GenObj_r3_rows_0014e5ec_tmp *entry;
  s32 state2;
  GenObj_r3_rows_0014e5ec_tmp3 *entry2;
  GenObj_r3_rows_0014e5ec_tmp4 *entry3;
  GenObj_r3_rows_0014e5ec_tmp5 *entry4;
  u32 result;
  float fvalue;
  entry3 = (void *) GT_LOAD_P(GenObj_r3_rows_0014e5ec_tmp5, value->f_c);
  entry2 = (void *) GT_LOAD_P(GenObj_r3_rows_0014e5ec_tmp, value->f_8);
  if (entry3->f_281 == '\x04')
  {
    if (((u8) entry2->f_d) != '\0')
    {
      entry2->f_530_u32 = 0;
    }
    entry2->f_5ec_u32 = 0x3f800000;
    return;
  }
  entry = gen_callee2_0013ab40(((void *) entry3) + 0x270);
  if (entry == 0)
  {
    entry = GT_LOAD_P(GenObj_r3_rows_0014e5ec_tmp, value->f_8);
    entry4 = GT_LOAD_P(GenObj_r3_rows_0014e5ec_tmp5, value->f_c);
    if (((u8) entry->f_d) == '\0')
    {
      if (value2 == 3)
      {
        fvalue = entry->f_538;
        entry->f_538_u32 = 0;
        fvalue = gt_fpu_sub(1.0f, fvalue);
        entry->f_5ec = fvalue;
        if (fvalue != 0.0f)
        {
          entry->f_510 = 0;
          entry->f_511 = 0;
        }
      }
      else
        if (value4 == '\0')
      {
        if (((entry4->f_272 != '\x01') || ((state2 = gen_callee_00157bc4(((void *) entry4) + 0x270), state2 != 0))) || (entry->f_53c <= 0.8f))
        {
          state2 = gen_callee_0014c770(((void *) entry4) + 0x270);
          if (state2 == 0)
          {
            state = ((u8) entry->f_5f9);
          }
          else
            if (0.1f < entry->f_53c)
          {
            fvalue = (float) gen_callee_00345d7c(gt_fpu_add(gt_fpu_mul(entry->f_6c4, entry->f_6c4), gt_fpu_mul(entry->f_6c8, entry->f_6c8)));
            if (fvalue < 0.2777778f)
            {
              entry->f_5ec_u32 = 0;
              goto label_1;
            }
            state = ((u8) entry->f_5f9);
          }
          else
          {
            state = ((u8) entry->f_5f9);
          }
          if (state == '\0')
          {
            entry->f_5ec_u32 = 0;
            fvalue = entry->f_538;
            if ((entry4->f_272 == '\x01') && (fvalue < entry->f_53c))
            {
              fvalue = entry->f_53c;
            }
            if (fvalue < 0.25f)
            {
              entry->f_5ec_u32 = 0x3f800000;
            }
          }
          else
          {
            entry->f_5ec_u32 = 0x3f800000;
            if (((s32) entry->f_58e) < ((s32) ((u32) entry4->f_23e)))
            {
              entry->f_5ec_u32 = 0;
            }
          }
        }
        else
        {
          entry->f_5ec_u32 = 0;
        }
      }
      else
      {
        entry->f_5ec_u32 = 0;
      }
    }
    else
    {
      entry->f_5ec_u32 = 0;
    }
    label_1:
    entry = gen_callee2_0014c770(((void *) entry3) + 0x270);

    if (entry == 0)
    {
      return;
    }
    if (0.1f <= entry2->f_53c)
    {
      fvalue = (float) gen_callee_00345d7c(gt_fpu_add(gt_fpu_mul(entry2->f_6c4, entry2->f_6c4), gt_fpu_mul(entry2->f_6c8, entry2->f_6c8)));
      if (fvalue < 0.2777778f)
      {
        return;
      }
      fvalue = entry2->f_580;
    }
    else
    {
      fvalue = entry2->f_580;
    }
    fvalue = gt_fpu_add(gt_fpu_mul(gt_fpu_sub(gt_fpu_add((float) entry3->f_23e, 500.0f), gt_fpu_cvt_s_w((s32) entry2->f_58e)), 0.0005f), gt_fpu_div(fvalue, gt_fpu_add(entry2->f_57c, fvalue)));
    if (fvalue < 0.0f)
    {
      fvalue = 0.0f;
    }
    else
      if (1.0f < fvalue)
    {
      fvalue = 1.0f;
    }
    if (entry2->f_530 < fvalue)
    {
      entry2->f_530 = fvalue;
    }
    if (value3 == '\0')
    {
      return;
    }
    if (((u8) entry2->f_5f8) != '\0')
    {
      return;
    }
    goto label_2;
  }
  if (((u8) entry2->f_d) == '\0')
  {
    if (((u8) entry2->f_5f9) == '\0')
    {
      entry2->f_5ec_u32 = 0;
      if (entry2->f_538 < 0.1f)
      {
        entry2->f_5ec_u32 = 0x3f800000;
      }
      goto label_3;
    }
    entry2->f_5ec_u32 = 0x3f800000;
    if (entry2->f_538 <= 0.1f)
      goto label_3;
    if (entry2->f_6c4 < 0.2777778f)
    {
      if ((-0.2777778f) < entry2->f_6c4)
      {
        entry2->f_5ec_u32 = 0;
      }
      goto label_3;
    }
    fvalue = entry2->f_5ec;
  }
  else
  {
    entry2->f_5ec_u32 = 0;
    label_3:
    fvalue = entry2->f_5ec;

  }
  if (fvalue == 0.0f)
  {
    return;
  }
  fvalue = entry2->f_6c4;
  if (((u8) entry2->f_5f8) == '\0')
  {
    fvalue = gt_fpu_neg(fvalue);
  }
  if ((-0.2777778f) <= fvalue)
  {
    result = gt_fpu_bits(gen_callee_0013c1ac(gt_fpu_from_bits(entry2->f_530_u32), gt_fpu_from_bits(gt_u32_from_ptr(entry2))));
    entry2->f_530_u32 = result;
  }
  if (value3 == '\0')
  {
    return;
  }
  if ((-0.2777778f) <= entry2->f_6c4)
  {
    return;
  }
  label_2:
  entry2->f_510 = 1;

  return;
}


