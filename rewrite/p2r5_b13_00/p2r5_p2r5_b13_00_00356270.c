/* GT PSP EBOOT 0x00356270 - leaf helper */
#include "p2r5_b13_00.h"
u32 p2r5_p2r5_b13_00_00356270(void *value, u32 value2)
{
  s32 state;
  u32 word;
  state = FUN_f5f9_00356018(value, value2);
  word = 0;
  if (state != 0xff)
  {
    FUN_00355b38(value, value + 0x202, 2, state);
    word = *((u32 *) (((state * 0x10) + value) + 8));
  }
  return word;
}
