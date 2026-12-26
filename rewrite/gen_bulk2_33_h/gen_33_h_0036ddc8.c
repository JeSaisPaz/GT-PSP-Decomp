/* GT PSP EBOOT 0x0036ddc8 - leaf helper */
#include "gen_bulk2_33_h.h"

u32 gen_33_h_0036ddc8(u32 value, u32 value2)
{
  GenFrame_0036ddc8 frame;
  u32 word;
  u32 word2;
  frame.f_30 = value;
  frame.f_2c = value2;
  gen_callee2_0036e314(&frame.f_30, &frame.f_28);
  if ((frame.f_28 == 2) || (frame.f_28 < 2))
  {
    return 0;
  }
  if (frame.f_28 != 4)
  {
    if (frame.f_20 < 0)
    {
      return 0;
    }
    if (frame.f_20 < 0x1f)
    {
      word2 = 0x3c - frame.f_20;
      word = ((frame.f_14 << 1) << ((~word2) & 0x1f)) | (frame.f_18 >> (word2 & 0x1f));
      if ((word2 & 0x20) != 0)
      {
        word = frame.f_14 >> (word2 & 0x1f);
      }
      if (frame.f_24 == 0)
      {
        return word;
      }
      return -word;
    }
  }
  if (frame.f_24 == 0)
  {
    return 0x7fffffff;
  }
  return 0x80000000;
}
