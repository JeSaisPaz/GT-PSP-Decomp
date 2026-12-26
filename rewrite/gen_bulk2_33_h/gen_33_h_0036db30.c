/* GT PSP EBOOT 0x0036db30 - leaf helper */
#include "gen_bulk2_33_h.h"

u32 gen_33_h_0036db30(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0036db30 frame;
  u32 result;
  frame.f_50 = value;
  frame.f_4c = value2;
  frame.f_48 = value3;
  frame.f_44 = value4;
  gen_callee2_0036e314(&frame.f_50, frame.f_40);
  gen_callee2_0036e314(&frame.f_48, frame.f_28);
  if ((frame.f_40[0] < 2) || (frame.f_28[0] < 2))
  {
    return 0xffffffff;
  }
  result = gen_callee_0036e440(frame.f_40, frame.f_28);
  return result;
}
