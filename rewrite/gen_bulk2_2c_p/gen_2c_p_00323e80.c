/* GT PSP EBOOT 0x00323e80 - leaf helper */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00323e80(u32 value, u8 *object2, s32 value3)
{
  u8 offset;
  u32 offset2;
  u32 offset3;
  s32 offset4;
  offset2 = value & 0xffff;
  offset4 = 0;
  offset3 = value >> 0x10;
  while (value3 != offset4)
  {
    offset = *object2;
    offset4 = offset4 + 1;
    object2 = ((u8 *) object2) + 1;
    offset2 = offset2 + offset;
    if (0xfff0 < offset2)
    {
      offset2 = offset2 - 0xfff1;
    }
    offset3 = offset3 + offset2;
    if (0xfff0 < offset3)
    {
      offset3 = offset3 - 0xfff1;
    }
  }

  return (offset3 << 0x10) | offset2;
}
