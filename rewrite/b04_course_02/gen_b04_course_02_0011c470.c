/* GT PSP EBOOT 0x0011c470 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011c470(Arg0Object_cf5fad *object, Arg1Object_8de780 *value2, u32 value3, u32 value4)
{
  LocalView_b04_course_02_0011c470_ptr *object_ptr;
  s32 state;
  u32 word;
  u32 value;
  u32 data_word;
  LocalView_b04_course_02_0011c470_ptr2 *item_ptr;
  u8 *cursor;
  (void) value3;
  state = FUN_1bdc_001221bc(object, value2, value4);
  if (state != 0)
  {
    FUN_00114298(value2->u32_5c8, 0, 0, 0);
    FUN_8cdc_001241e4(GT_LOAD_P(LocalView_b04_course_02_NestedView_0011c470_1, object->ptr_1e0), 0);
    return;
  }
  cursor = GT_LOAD_P(void, GT_LOAD_P(LocalView_b04_course_02_NestedView_0011c470_1, object->ptr_1e0)->voidptr_1fb4);
  item_ptr = (void *) (cursor + 0x10);
  object_ptr = (void *) object;
  do
  {
    word = item_ptr->u32_4;
    value = item_ptr->u32_8;
    data_word = item_ptr->u32_c;
    object_ptr->u32_10 = item_ptr->u32_0;
    item_ptr = ((void *) item_ptr) + 0x10;
    object_ptr->u32_14 = word;
    object_ptr->u32_18 = value;
    object_ptr->u32_1c = data_word;
    object_ptr = (void *) (&object_ptr->u32_10);
  }
  while (((void *) item_ptr) != ((void *) (cursor + 0x1e0)));
  if (GT_LOAD_P(LocalView_b04_course_02_NestedView_0011c470_1, object->ptr_1e0)->s8_1fc5 == '\x01')
  {
    GT_LOAD_P(LocalView_b04_course_02_NestedView_0011c470_1, object->ptr_1e0)->s8_1fc5 = 0;
  }
  return;
}
