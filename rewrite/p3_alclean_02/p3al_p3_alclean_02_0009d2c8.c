/* GT PSP EBOOT 0x0009d2c8 - leaf helper */
#include "p3_alclean_02.h"
void p3al_p3_alclean_02_0009d2c8(Arg0Object_76640e *value)
{
  void *aux_ptr;
  s32 offset;
  s32 delta;
  void *cursor;
  delta = 0;
  if (0 < value->s32_14)
  {
    cursor = GT_LOAD_P(void, value->voidptr_20);
    while (1)
    {
      offset = delta * 4;
      delta = delta + 1;
      *((u32 *) (offset + cursor)) = 0;
      if (value->s32_14 <= delta)
        break;
      cursor = GT_LOAD_P(void, value->voidptr_20);
    }

  }
  return;
}
