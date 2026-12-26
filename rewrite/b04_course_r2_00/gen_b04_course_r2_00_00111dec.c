/* GT PSP EBOOT 0x00111dec - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00111dec(Arg0Object_20deab *value)
{
  s32 offset;
  s32 state;
  s32 delta;
  s32 distance;
  void *aux_ptr;
  LocalView_b04_course_r2_00_00111dec_tmp6 *object_ptr;
  LocalView_b04_course_r2_00_00111dec_ptr *item_ptr;
  u8 *cursor;
  offset = FUN_00111d8c(value);
  state = FUN_00111d9c(value);
  delta = value->s32_4;
  GT_STORE_P(value->ptr_4 , (void *) value);
  cursor = ((u8 *) value) - delta;
  if (offset < state)
  {
    value = ((void *) value) + (offset * 4);
    item_ptr = (void *) (&value->s32_14);
    distance = value->s32_14;
    object_ptr = ((void *) value) + 0x10;
    while (1)
    {
      offset = offset + 1;
      GT_STORE_P(object_ptr->ptr_4 , (void *) (distance + cursor));
      aux_ptr = GT_LOAD_P(void, item_ptr->voidptr_0);
      item_ptr = ((void *) item_ptr) + 4;
      FUN_00111db4(aux_ptr, cursor);
      if (state == offset)
        break;
      distance = object_ptr->s32_8;
      object_ptr = (void *) (&object_ptr->ptr_4);
    }

  }
  return;
}
