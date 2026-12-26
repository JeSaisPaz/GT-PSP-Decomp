/* GT PSP EBOOT 0x003f6640 - leaf helper */
#include "p2r9s_b15_00.h"
void p2r9s_p2r9s_b15_00_003f6640(s32 value, s32 value2, u32 value3, s32 value4)
{
  s32 state;
  s32 offset;
  state = (((value2 - value) >> 3) + 1) / 2;
  offset = value + (state * 8);
  if (value4 < state)
  {
    p2r9s_p2r9s_b15_00_003f6640(value, offset, value3, value4);
    p2r9s_p2r9s_b15_00_003f6640(offset, value2, value3, value4);
  }
  else
  {
    FUN_003f607c(value, offset, value3);
    FUN_0574_003f607c(offset, value2, value3, offset);
  }
  FUN_003f63e0(value, offset, value2, (offset - value) >> 3, (value2 - offset) >> 3, value3, value4, offset);
  return;
}
