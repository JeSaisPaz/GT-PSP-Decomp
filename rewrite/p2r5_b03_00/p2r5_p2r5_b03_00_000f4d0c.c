/* GT PSP EBOOT 0x000f4d0c - leaf helper */
#include "p2r5_b03_00.h"
u32 p2r5_p2r5_b03_00_000f4d0c(void *value, u32 value2, s32 value3)
{
  u32 word;
  if (((((s32) value2) < 0) || (3 < ((s32) value2))) || ((word = 0, (((*((s32 *) ((((((s32) value2) >> 5) * 4) + value) + 0x2c))) >> (value2 & 0x1f)) & 1U) == 0)))
  {
    word = *((u32 *) (((((value2 * 2) + value3) * 4) + value) + 4));
  }
  return word;
}
