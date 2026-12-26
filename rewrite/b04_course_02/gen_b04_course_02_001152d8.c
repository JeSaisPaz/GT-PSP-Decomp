/* GT PSP EBOOT 0x001152d8 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_001152d8(Arg0Object_466e76 *object, u32 value2, u32 value3, u32 value4)
{
  LocalView_b04_course_02_001152d8_ptr *object_ptr;
  u8 *cursor;
  float value_f;
  u32 word;
  u32 value;
  LocalView_b04_course_02_001152d8_ptr2 *item_ptr;
  (void) value3;
  cursor = FUN_001221bc(object, value2, value4);
  if (cursor == 0)
  {
    cursor = FUN_c601_001237a4(object->u32_1e0, 0xc);
    item_ptr = (void *) (cursor + 0x10);
    object_ptr = (void *) object;
    do
    {
      value_f = GenBitsF32((u32) item_ptr->u32_4);
      word = item_ptr->u32_8;
      value = item_ptr->u32_c;
      object_ptr->u32_10 = item_ptr->u32_0;
      item_ptr = ((void *) item_ptr) + 0x10;
      object_ptr->f32_14 = value_f;
      object_ptr->u32_18 = word;
      object_ptr->u32_1c = value;
      object_ptr = (void *) (&object_ptr->u32_10);
    }
    while (((void *) item_ptr) != ((void *) (cursor + 0x1e0)));
    value_f = object->f32_50;
  }
  else
  {
    cursor = FUN_c601_001237a4(object->u32_1e0, 3);
    item_ptr = (void *) (cursor + 0x10);
    object_ptr = (void *) object;
    do
    {
      value_f = GenBitsF32((u32) item_ptr->u32_4);
      word = item_ptr->u32_8;
      value = item_ptr->u32_c;
      object_ptr->u32_10 = item_ptr->u32_0;
      item_ptr = ((void *) item_ptr) + 0x10;
      object_ptr->f32_14 = value_f;
      object_ptr->u32_18 = word;
      object_ptr->u32_1c = value;
      object_ptr = (void *) (&object_ptr->u32_10);
    }
    while (((void *) item_ptr) != ((void *) (cursor + 0x1e0)));
    value_f = object->f32_50;
  }
  object->f32_1e4 = value_f;
  object->f32_1e8 = object->f32_54;
  object->f32_1ec = object->f32_58;
  object->f32_1f0 = object->f32_5c;
  return;
}
