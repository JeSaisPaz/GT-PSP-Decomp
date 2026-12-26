/* GT PSP EBOOT 0x0015ca48 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_0015ca48(GenObj_r3_rows_arg0_570bc0 *object, s32 value2, s32 value3)
{
  s32 word;
  float fvalue;
  float fvalue2;
  object->f_0 = value2;
  if (value2 == 2)
  {
    word = 100;
    if (((-1) < value3) && ((word = 0, value3 < 0x65)))
    {
      word = 100 - value3;
    }
    fvalue2 = gt_fpu_add(gt_fpu_mul(gt_fpu_cvt_s_w(word), 0.01f), 1.0f);
    object->f_c = (s32) gt_fpu_bits(fvalue2);
    fvalue = gt_fpu_sub(gt_fpu_mul(fvalue2, fvalue2), 1.0f);
    fvalue = gt_fpu_div(gt_fpu_mul(fvalue, fvalue), gt_fpu_mul(gt_fpu_mul(fvalue2, fvalue2), -4.0f));
    object->f_4 = (s32) gt_fpu_bits(fvalue);
    fvalue = (float) gen_callee_00345d7c(gt_fpu_neg(fvalue));
    object->f_8 = (s32) gt_fpu_bits(gt_fpu_mul(gt_fpu_neg(fvalue2), fvalue));
  }
  else
    if (value2 == 3)
  {
    fvalue = 0.0f;
    if ((0 < value3) && ((fvalue = 100.0f, value3 < 0x65)))
    {
      fvalue = gt_fpu_cvt_s_w(value3);
    }
    object->f_4 = 0;
    object->f_c = (s32) gt_fpu_bits(gt_fpu_mul(fvalue, 0.01f));
    object->f_8 = (s32) gt_fpu_bits(gt_fpu_sub(1.0f, gt_fpu_mul(fvalue, 0.01f)));
  }
  else
    if (value2 == 1)
  {
    fvalue = 0.0f;
    if ((0 < value3) && ((fvalue = 100.0f, value3 < 0x65)))
    {
      fvalue = gt_fpu_cvt_s_w(value3);
    }
    object->f_c = (s32) gt_fpu_bits(gt_fpu_mul(fvalue, 0.01f));
    if (gt_fpu_mul(fvalue, 0.01f) < 0.001f)
    {
      object->f_c = 0x3a83126f;
    }
    fvalue2 = gt_fpu_from_bits((u32) object->f_c);
    fvalue = gt_fpu_div(gt_fpu_sub(1.0f, fvalue2), gt_fpu_mul(fvalue2, -2.0f));
    object->f_4 = (s32) gt_fpu_bits(fvalue);
    object->f_8 = (s32) gt_fpu_bits(gt_fpu_mul(fvalue, gt_fpu_mul(fvalue, gt_fpu_neg(fvalue2))));
  }
  else
  {
    object->f_c = 0;
    object->f_4 = 0;
    object->f_8 = 0;
  }
  return;
}


