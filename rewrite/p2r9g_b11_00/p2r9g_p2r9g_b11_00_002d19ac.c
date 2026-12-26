/* GT PSP EBOOT 0x002d19ac - leaf helper */
#include "p2r9g_b11_00.h"
u32 p2r9g_p2r9g_b11_00_002d19ac(s32 value, s32 value2, s32 value3)
{
  u8 word;
  word = 1;
  if (value2 != value3)
  {
    if (((-1) < value2) && ((-1) < value3))
    {
      return (u8) ((*((s8 *) ((__INTPTR_TYPE__) ((value2 + value) + 100)))) == (*((s8 *) ((__INTPTR_TYPE__) ((value3 + value) + 100)))));
    }
    word = 0;
  }
  return (u8) (word);
}
