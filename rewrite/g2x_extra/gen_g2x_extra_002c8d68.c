/* GT PSP EBOOT 0x002c8d68 - leaf helper */
#include "g2x_extra.h"
u32 gen_g2x_extra_002c8d68(s32 value, u32 value2, u32 value3)
{
  Frame_002c8d68 frame;
  u32 result;
  u32 word;
  frame.slot_1c = 0x10000;
  if (value3 < 0x21)
  {
    frame.slot_1c = value3 << 0xb;
  }
  frame.slot_20 = value2;
  result = FUN_00308650(value + 0x40, &frame.slot_20);
  word = result;
  if (((-1) < ((s32) result)) && ((word = 0xffffffff, (result & 0x7ff) == 0)))
  {
    word = ((s32) result) >> 0xb;
  }
  return word;
}
