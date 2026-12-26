/* GT PSP EBOOT 0x002baca0 - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_002baca0(Arg0Object_8c1e43 *value)
{
  u32 offset;
  u32 delta;
  void *aux_ptr;
  s32 distance;
  LocalView_p3_alclean_04_002baca0_ptr *object_ptr;
  void *cursor;
  object_ptr = ((void *) value) + 0x1c;
  FUN_003304e0(((void *) value) + 0x11c);
  distance = 0;
  do
  {
    cursor = GT_LOAD_P(void, object_ptr->voidptr_c);
    object_ptr->u32_4 = 0;
    if (((cursor != 0) && ((delta = object_ptr->u32_8, delta != 0))) && ((offset = 0, object_ptr->u32_0 != 0)))
    {
      while (1)
      {
        *((u32 *) ((offset * 4) + cursor)) = delta + (offset * 0x20);
        offset = offset + 1;
        if (object_ptr->u32_0 <= offset)
          break;
        cursor = GT_LOAD_P(void, object_ptr->voidptr_c);
        delta = object_ptr->u32_8;
      }

    }
    distance = distance + 1;
    object_ptr = ((void *) object_ptr) + 0x10;
  }
  while (distance != 0x10);
  FUN_0033057c(((void *) value) + 0x11c);
  FUN_002bb6e0(((void *) value) + 0x144, 0);
  distance = 0;
  do
  {
    distance = distance + 1;
    value->u32_c = 0;
    value = ((void *) value) + 4;
  }
  while (distance != 4);
  return;
}
