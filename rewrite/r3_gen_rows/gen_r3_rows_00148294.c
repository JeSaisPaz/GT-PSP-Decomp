/* GT PSP EBOOT 0x00148294 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_00148294(GenObj_r3_rows_arg0_62b435 *value, GenObj_r3_rows_arg1_96fc7f *value2)
{
  u8 state;
  s16 word;
  float fvalue;
  float fvalue2;
  if (value->f_113 == 0)
  {
    label_1:
    value2->f_fc_u32 = 0;

  }
  else
  {
    value2->f_fc = gt_fpu_mul((float) value->f_113, 0.1f);
    if (value->f_116 == '\0')
    {
      value2->f_fc_u32 = 0;
    }
    else
    {
      if (value->f_118 != '\0')
      {
        if (value->f_11a != '\0')
        {
          fvalue = value2->f_fc;
          goto label_2;
        }
        goto label_1;
      }
      value2->f_fc_u32 = 0;
    }
  }
  fvalue = value2->f_fc;
  label_2:
  if (fvalue == 0.0f)
  {
    value2->f_f8_u32 = 0;
    value2->f_d6_u16 = 0;
    value2->f_d8 = 0;
    value2->f_e4_u32 = 0;
    value2->f_ec_u32 = 0;
    value2->f_f4_u32 = 0;
    value2->f_d4_u16 = 0;
    value2->f_d9 = 0;
    value2->f_e8_u32 = 0;
    value2->f_f0_u32 = 0;
    return;
  }

  state = value->f_114;
  value2->f_d8 = state;
  if (2 < state)
  {
    value2->f_d8 = 0;
  }
  fvalue2 = gt_fpu_mul((float) value->f_118_u8, 0.1f);
  value2->f_e4 = fvalue2;
  value2->f_ec = gt_fpu_mul((float) value->f_11a_u8, 0.1f);
  state = value->f_116_u8;
  value2->f_f8_u32 = 0;
  word = ((u16) state) * 100;
  value2->f_d4 = word;
  fvalue = gt_fpu_cvt_s_w((s32) word);
  value2->f_d9 = 0;
  value2->f_e8_u32 = 0;
  value2->f_f0_u32 = 0;
  value2->f_d6_u16 = 0;
  value2->f_f4 = gt_fpu_div(fvalue2, gt_fpu_mul(fvalue, fvalue));
  if ((((((((u32) value->f_119) + ((u32) value->f_11b)) + ((u32) value->f_117)) != 0) && (value->f_119 != 0)) && (value->f_117 != 0)) && (value->f_11b != 0))
  {
    state = value->f_115;
    value2->f_d9 = state;
    if (2 < state)
    {
      value2->f_d9 = 0;
    }
    fvalue2 = gt_fpu_mul((float) value->f_119, 0.1f);
    value2->f_e8 = fvalue2;
    value2->f_f0 = gt_fpu_mul((float) value->f_11b, 0.1f);
    word = ((u16) value->f_117) * 100;
    value2->f_d6 = word;
    fvalue = gt_fpu_cvt_s_w((s32) word);
    value2->f_f8 = gt_fpu_div(fvalue2, gt_fpu_mul(fvalue, fvalue));
  }
  return;
}


