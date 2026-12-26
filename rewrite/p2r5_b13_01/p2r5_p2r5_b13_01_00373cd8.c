/* GT PSP EBOOT 0x00373cd8 - leaf helper */
#include "p2r5_b13_01.h"
u64 p2r5_p2r5_b13_01_00373cd8(s32 value, s32 value2)
{
  s32 offset;
  s32 delta;
  delta = value / value2;
  offset = GenSrem(value, value2);
  if (value2 == 0)
  {
    GenTrap();
  }
  if (value < 0)
  {
    if (0 < offset)
    {
      return (((u64) (offset + value2)) << 32) | ((u32) (delta + (-1)));
    }
  }
  else
    if (offset < 0)
  {
    return (((u64) (offset - value2)) << 32) | ((u32) (delta + 1));
  }
  return (((u64) offset) << 32) | ((u32) delta);
}
