/* GT PSP EBOOT 0x000f4aa4 - leaf helper */
#include "p2r5_b03_00.h"
s32 p2r5_p2r5_b03_00_000f4aa4(void *value, u32 value2)
{
  s32 *aux_ptr;
  s32 offset;
  s32 delta;
  if (((((s32) value2) < 0) || (3 < ((s32) value2))) || ((delta = 0, (((*((s32 *) ((((((s32) value2) >> 5) * 4) + ((u8 *) value)) + 0x2c))) >> (value2 & 0x1f)) & 1U) == 0)))
  {
    aux_ptr = (void *) (((u8 *) value) + (value2 * 8));
    delta = 0;
    offset = 0;
    do
    {
      aux_ptr = (s32 *) (((u8 *) aux_ptr) + 4);
      offset = offset + 1;
      delta = delta + ((u32) ((*aux_ptr) != 0));
    }
    while (offset != 2);
  }
  return delta;
}
