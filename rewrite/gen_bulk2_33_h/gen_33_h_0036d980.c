/* GT PSP EBOOT 0x0036d980 - leaf helper */
#include "gen_bulk2_33_h.h"

u32 gen_33_h_0036d980(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0036d980 frame;
  u32 result;
  frame.f_50 = value;
  frame.f_4c = value2;
  frame.f_48 = value3;
  frame.f_44 = value4;
  gen_callee2_0036e314(&frame.f_50, frame.f_40);
  gen_callee2_0036e314(&frame.f_48, frame.f_28);
  result = 1;
  if ((1 < frame.f_40[0]) && (1 < frame.f_28[0]))
  {
    result = gen_callee_0036e440(frame.f_40, frame.f_28);
  }
  return result;
}
