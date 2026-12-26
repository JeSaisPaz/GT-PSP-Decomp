/* GT PSP EBOOT 0x000f4b18 - leaf helper */
#include "p2r5_b03_00.h"
s32 p2r5_p2r5_b03_00_000f4b18(void *value)
{
  s32 offset;
  u32 delta;
  s32 distance;
  distance = 0;
  delta = 0;
  offset = 0;
  do
  {
    if ((((s32) delta) < 0) || ((((*((s32 *) (((offset * 4) + value) + 0x2c))) >> (delta & 0x1f)) & 1U) == 0))
    {
      offset = FUN_000f4aa4(value, delta);
      distance = distance + offset;
    }
    delta = delta + 1;
    offset = ((s32) delta) >> 5;
  }
  while (delta != 4);
  return distance;
}
