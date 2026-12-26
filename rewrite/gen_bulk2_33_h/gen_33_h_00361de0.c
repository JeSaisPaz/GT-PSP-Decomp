/* GT PSP EBOOT 0x00361de0 - leaf helper */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_00361de0(u32 value, u32 value2)
{
  GenFrame_00361de0 frame;
  u32 state;
  u64 result;
  if ((value2 & 0x7fffffff) < 0x3fe921fc)
  {
    result = gen_callee_00369284(value, value2, 0, 0, 0);
    return result;
  }
  if ((value2 & 0x7fffffff) < 0x7ff00000)
  {
    state = gen_callee_0036575c(value, value2, &frame.f_20);
    state = state & 3;
    if (state == 1)
    {
      result = gen_callee_00368158(frame.f_20, frame.f_1c, frame.f_18, frame.f_14);
    }
    else
      if (state == 2)
    {
      result = gen_callee_00369284(frame.f_20, frame.f_1c, frame.f_18, frame.f_14, 1);
      result = result ^ 0x8000000000000000;
    }
    else
      if (state == 0)
    {
      result = gen_callee_00369284(frame.f_20, frame.f_1c, frame.f_18, frame.f_14, 1);
    }
    else
    {
      result = gen_callee_00368158(frame.f_20, frame.f_1c, frame.f_18, frame.f_14);
      result = result ^ 0x8000000000000000;
    }
  }
  else
  {
    result = gen_callee_0036d2b0(value, value2, value, value2);
  }
  return result;
}
