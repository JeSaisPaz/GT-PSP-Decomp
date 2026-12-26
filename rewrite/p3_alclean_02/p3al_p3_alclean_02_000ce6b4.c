/* GT PSP EBOOT 0x000ce6b4 - leaf helper */
#include "p3_alclean_02.h"
s32 p3al_p3_alclean_02_000ce6b4(void *value, void *value2, s32 value3)
{
  s32 state;
  LocalView_p3_alclean_02_000ce6b4_tmp2 *object_ptr;
  s32 word;
  word = 0;
  state = FUN_000ce6a0((value + (value3 * 0xc)) + 0xc, value2);
  object_ptr = (value3 * 4) + value;
  if (state == 0)
  {
    object_ptr->u32_10c = 0;
    object_ptr->u32_cc = 0;
  }
  else
    if (state == 1)
  {
    word = object_ptr->s32_cc + 1;
    object_ptr->s32_cc = word;
  }
  else
  {
    word = -1;
    if ((object_ptr->s32_cc == 0) && (object_ptr->s32_10c == 0))
    {
      word = 1;
      object_ptr->u32_10c = 1;
    }
  }
  FUN_000cddac(((value3 * 0xc) + value) + 0x14c, value2);
  return word;
}
