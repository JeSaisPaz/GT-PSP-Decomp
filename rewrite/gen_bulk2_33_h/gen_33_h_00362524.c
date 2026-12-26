/* GT PSP EBOOT 0x00362524 - leaf helper */
#include "gen_bulk2_33_h.h"

float gen_33_h_00362524(float fvalue)
{
  GenFrame_00362524 frame;
  u32 result;
  float fvalue2;
  u32 state;
  if (((gt_fpu_bits(fvalue) & 0x7fffffffu)) < 0x3f490fd9)
  {
    fvalue2 = (float) gen_callee_00369ef8(fvalue, 0, 0);
    return fvalue2;
  }
  if (0x7f7fffff < ((gt_fpu_bits(fvalue) & 0x7fffffffu)))
  {
    return fvalue - fvalue;
  }
  result = gen_callee_00367afc(fvalue, &frame.f_20);
  state = result & 3;
  if (state == 1)
  {
    fvalue2 = (float) gen_callee_00369564(frame.f_20, frame.f_1c);
    return fvalue2;
  }
  if (state == 2)
  {
    fvalue2 = (float) gen_callee_00369ef8(frame.f_20, frame.f_1c, 1);
    return -fvalue2;
  }
  if (state == 0)
  {
    fvalue2 = (float) gen_callee_00369ef8(frame.f_20, frame.f_1c, 1);
    return fvalue2;
  }
  fvalue2 = (float) gen_callee_00369564(frame.f_20, frame.f_1c);
  return -fvalue2;
}
