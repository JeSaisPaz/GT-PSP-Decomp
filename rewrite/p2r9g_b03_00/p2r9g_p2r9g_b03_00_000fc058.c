/* GT PSP EBOOT 0x000fc058 - leaf helper */
#include "p2r9g_b03_00.h"
void p2r9g_p2r9g_b03_00_000fc058(Arg0Object_0c11c2 *value)
{
  LocalView_p2r9g_b03_00_000fc058_tmp *object_ptr;
  void *cursor;
  s32 offset;
  cursor = ((u8 *) value) - value->s32_4;
  object_ptr = ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b03_00_000fc058_tmp, value->ptr_14))) + cursor;
  GT_STORE_P(value->ptr_4 , (void *) ((void *) value));
  offset = 0;
  GT_STORE_P(value->ptr_14 , (void *) object_ptr);
  if (0 < value->s32_10)
  {
    while (1)
    {
      object_ptr = ((void *) object_ptr) + (offset * 0x20);
      offset = offset + 1;
      GT_STORE_P(object_ptr->ptr_4 , (void *) (cursor + object_ptr->s32_4));
      GT_STORE_P(object_ptr->ptr_c , (void *) (cursor + object_ptr->s32_c));
      if (value->s32_10 <= offset)
        break;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000fc058_tmp, value->ptr_14);
    }

  }
  return;
}
