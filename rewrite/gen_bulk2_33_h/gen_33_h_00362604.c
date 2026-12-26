/* GT PSP EBOOT 0x00362604 - leaf helper */
#include "gen_bulk2_33_h.h"

float gen_33_h_00362604(float fvalue)
{
  GenFrame_00362604 frame;
  u32 result;
  s32 result2;
  float fvalue2;
  float fvalue3;
  result2 = 1;
  fvalue3 = 0;
  if (0x3f490fda < ((gt_fpu_bits(fvalue) & 0x7fffffffu)))
  {
    if (0x7f7fffff < ((gt_fpu_bits(fvalue) & 0x7fffffffu)))
    {
      return fvalue - fvalue;
    }
    result = gen_callee_00367afc(fvalue, &frame.f_20);
    result2 = ((result & 1) * (-2)) + 1;
    fvalue3 = frame.f_1c;
    fvalue = frame.f_20;
  }
  fvalue2 = (float) gen_callee_00369fd0(fvalue, fvalue3, result2);
  return fvalue2;
}
