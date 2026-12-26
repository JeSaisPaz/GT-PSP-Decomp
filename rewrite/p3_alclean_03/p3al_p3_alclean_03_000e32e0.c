/* GT PSP EBOOT 0x000e32e0 - leaf helper */
#include "p3_alclean_03.h"
u32 p3al_p3_alclean_03_000e32e0(Arg0Object_c0045c *value, s32 value2)
{
  void *cursor;
  u32 word;
  word = 0;
  if (value->s32_8 != 0)
  {
    cursor = FUN_edc6_000db13c(value->s32_8, value->u32_4);
    word = *((u32 *) (((value2 * 4) + cursor) + 0x144));
  }
  return word;
}
