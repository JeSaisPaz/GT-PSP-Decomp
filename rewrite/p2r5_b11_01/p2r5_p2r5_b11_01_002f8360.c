/* GT PSP EBOOT 0x002f8360 - leaf helper */
#include "p2r5_b11_01.h"
void p2r5_p2r5_b11_01_002f8360(void *value, s32 value2, u32 value3)
{
  s32 state;
  u8 word;
  u8 *aux_ptr;
  s32 offset;
  u32 delta;
  s32 status;
  s32 distance;
  delta = 0;
  distance = 0;
  if (0 < value2)
  {
    do
    {
      while (status = distance + 1, offset = status, status < value2)
      {
        do
        {
          aux_ptr = value + (((s32) delta) >> 3);
          word = (u8) (1 << (delta & 7));
          *aux_ptr = (~word) & (*aux_ptr);
          state = FUN_002f8230(value2, value3, distance, offset);
          offset = offset + 1;
          delta = delta + 1;
          if (state == 0)
          {
            *aux_ptr = word | (*aux_ptr);
          }
        }
        while (value2 != offset);
        distance = status;
      }

      distance = status;
    }
    while (value2 != status);
  }
  return;
}
