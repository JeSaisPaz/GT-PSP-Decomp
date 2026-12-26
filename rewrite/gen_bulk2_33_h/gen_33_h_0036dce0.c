/* GT PSP EBOOT 0x0036dce0 - leaf helper */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_0036dce0(u32 value)
{
  GenFrame_0036dce0 frame;
  u64 result;
  frame.f_2c = -(((s32) value) >> 0x1f);
  frame.f_30 = 3;
  if (value == 0)
  {
    frame.f_30 = 2;
  }
  else
  {
    frame.f_28 = 0x3c;
    if (frame.f_2c == 0)
    {
      frame.f_20 = value;
      frame.f_1c = ((s32) value) >> 0x1f;
    }
    else
    {
      frame.f_20 = -value;
      if (value == 0x80000000)
      {
        return (((u64) gen_data_004b294c) << 32) | gen_data_004b2948;
      }
      frame.f_1c = ((s32) frame.f_20) >> 0x1f;
    }
    if (frame.f_1c < 0x10000000)
    {
      frame.f_28 = 0x3c;
      do
      {
        frame.f_1c = (frame.f_20 >> 0x1f) | (frame.f_1c << 1);
        frame.f_20 = frame.f_20 << 1;
        frame.f_28 = frame.f_28 + (-1);
      }
      while (frame.f_1c < 0x10000000);
      result = gen_callee_0036e030(&frame.f_30);
      return result;
    }
  }
  result = gen_callee_0036e030(&frame.f_30);
  return result;
}
