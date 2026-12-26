/* GT PSP EBOOT 0x002bb704 - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_002bb704(Arg0Object_cbe8e7 *value)
{
  void *cursor;
  void *aux_ptr;
  cursor = GT_LOAD_P(void, value->voidptr_4);
  while (cursor != 0)
  {
    aux_ptr = FUN_002bb6f0(value, cursor);
    *((u32 *) (((value->s32_c * 8) + cursor) + 0x1c)) = 0;
    *((u32 *) (((value->s32_c * 8) + cursor) + 0x18)) = 0;
    cursor = aux_ptr;
  }

  value->u32_8 = 0;
  value->u32_4 = 0;
  return;
}
