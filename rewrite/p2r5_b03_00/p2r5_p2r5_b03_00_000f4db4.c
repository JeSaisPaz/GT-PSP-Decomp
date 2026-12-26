/* GT PSP EBOOT 0x000f4db4 - leaf helper */
#include "p2r5_b03_00.h"
u32 p2r5_p2r5_b03_00_000f4db4(void *value, u32 value2)
{
  s32 offset;
  if ((((((s32) value2) < 0) || (3 < ((s32) value2))) || ((((*((s32 *) ((((((s32) value2) >> 5) * 4) + value) + 0x2c))) >> (value2 & 0x1f)) & 1U) == 0)) && ((offset = (s32) (*((s8 *) ((value2 + value) + 0x24))), (-1) < offset)))
  {
    return *((u32 *) (((((value2 * 2) + offset) * 4) + value) + 4));
  }
  return 0;
}
