/* GT PSP EBOOT 0x002c6754 - leaf helper */
#include "p3_alclean_05.h"
u32 p3al_p3_alclean_05_002c6754(u32 value, void *value2, void *value3)
{
  u8 *value2_bytes = (u8 *) value2;
  u8 offset;
  u32 word;
  s32 delta;
  u32 state;
  s8 *aux_ptr;
  u32 distance;
  (void) value;
  if ((value2 == 0) || (value3 == 0))
  {
    word = 0x80001000;
  }
  else
  {
    delta = FUN_00331f60(value2);
    if (((delta - 0x22U) < 2) && ((delta = FUN_00378598(value2, gen_arru8_004b09bc, 2), delta == 0)))
    {
      FUN_f1a2_00332018(value3, 0, 0x10);
      distance = 0;
      while (1)
      {
        state = FUN_00331f60((void *) (value2_bytes + 2));
        if (state <= distance)
          break;
        offset = FUN_0037a8a4((s32) (*((s8 *) ((value2_bytes + 2) + distance))));
        if (((u8) (offset - 0x30)) < 10)
        {
          offset = offset - 0x30;
        }
        else
          if (((u8) (offset + 0x9f)) < 6)
        {
          offset = offset + 0xa9;
        }
        state = distance ^ 1;
        aux_ptr = (void *) (((u8 *) value3) + (distance >> 1));
        distance = distance + 1;
        if ((state & 1) != 0)
        {
          offset = offset << 4;
        }
        *aux_ptr = offset + (*aux_ptr);
      }

      word = 0;
    }
    else
    {
      word = 0x80001004;
    }
  }
  return word;
}
