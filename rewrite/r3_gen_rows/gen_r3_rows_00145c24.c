/* GT PSP EBOOT 0x00145c24 - leaf helper */
#include "r3_gen_rows.h"
#include "../include/gt_fpu.h"

float gen_r3_rows_00145c24(GenObj_r3_rows_arg0_a97ca8 *value)
{
  GenFrame_00145c24 frame;
  float *cursor;
  s32 offset;
  s32 offset2;
  u32 result;
  float fvalue;
  float fvalue2;
  float fvalue3;
  if (((u8) value->f_251) == '\0')
  {
    fvalue3 = 0.0f;
    offset = 0x5a;
    fvalue2 = 0.017453292f;
    offset2 = 0;
    do
    {
      result = gt_fpu_bits(gen_callee_00145b9c(gt_fpu_mul(gt_fpu_cvt_s_w(offset2), fvalue2), frame.f_40));
      fvalue = (float) gen_callee3_001427ac(gt_fpu_from_bits(result), &value->f_6c);
      if (fvalue3 < gt_fpu_mul(fvalue, frame.f_40[0]))
      {
        offset = offset2;
        fvalue3 = gt_fpu_mul(fvalue, frame.f_40[0]);
      }
      offset2 = offset2 + 1;
    }
    while (offset2 != 0x2e);
    fvalue2 = gt_fpu_mul(gt_fpu_cvt_s_w(offset), fvalue2);
  }
  else
  {
    fvalue2 = 0.0f;
    if (0 < value->f_6c)
    {
      fvalue3 = 0.0f;
      cursor = GT_LOAD_P(void, value->f_74);
      offset = 0;
      fvalue = *cursor;
      while (1)
      {
        offset2 = offset * 4;
        cursor = cursor + 1;
        offset = offset + 1;
        if (fvalue3 < fvalue)
        {
          fvalue2 = *((float *) (GT_LOAD_P(void, value->f_70) + offset2));
          fvalue3 = fvalue;
        }
        if (offset == value->f_6c)
          break;
        fvalue = *cursor;
      }

    }
  }
  return fvalue2;
}


