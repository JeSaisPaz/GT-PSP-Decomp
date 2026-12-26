/* GT PSP EBOOT 0x00317268 - leaf helper */
#include "p2r5_b12_00.h"
s32 p2r5_p2r5_b12_00_00317268(s32 value, void *value2, s32 value3)
{
  s32 offset;
  s32 delta;
  delta = 0;
  offset = value3;
  while (1)
  {
    value3 = value3 >> 1;
    if (value < ((s32) ((u32) (*((u16 *) ((value3 * 2) + value2))))))
    {
      offset = value3;
    }
    else
    {
      delta = value3;
    }
    if (offset <= (delta + 1))
      break;
    value3 = delta + offset;
  }

  return delta;
}
