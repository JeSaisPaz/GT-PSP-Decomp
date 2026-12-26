/* GT PSP EBOOT 0x001267f0 - leaf helper */
#include "b04_course_03.h"
Arg3Object_8ff092 *gen_b04_course_03_001267f0(u32 value, void *value2, Arg2Object_cbb241 *value3, Arg3Object_8ff092 *value4)
{
  Frame_001267f0 frame;
  u16 result;
  u32 *aux_ptr;
  u32 call_result;
  u32 out_value;
  void *cursor;
  u32 word;
  u32 data_word;
  LocalView_b04_course_03_001267f0_ptr2 *object_ptr;
  LocalView_b04_course_03_001267f0_ptr3 *item_ptr;
  u32 *temp_ptr;
  (void) value;
  FUN_00125980(value4);
  call_result = FUN_192f_0031d894(value3);
  out_value = FUN_0031d4d8(call_result, 0);
  value4->u32_20 = (out_value & 0x1ff) | value4->u32_20;
  result = value3->u16_2;
  FUN_0031ca78(frame.slot_110, value3);
  aux_ptr = frame.slot_200;
  temp_ptr = frame.slot_110;
  do
  {
    item_ptr = (void *) temp_ptr;
    object_ptr = (void *) aux_ptr;
    call_result = item_ptr->u32_4;
    word = item_ptr->u32_8;
    data_word = item_ptr->u32_c;
    object_ptr->u32_0 = item_ptr->u32_0;
    temp_ptr = ((void *) item_ptr) + 0x10;
    object_ptr->u32_4 = call_result;
    object_ptr->u32_8 = word;
    object_ptr->u32_c = data_word;
    aux_ptr = &object_ptr->u32_10;
  }
  while (temp_ptr != ((u32 *) (((u8 *) frame.slot_110) + 224)));
  call_result = item_ptr->u32_14;
  word = item_ptr->u32_18;
  object_ptr->u32_10 = *temp_ptr;
  object_ptr->u32_18 = word;
  object_ptr->u32_14 = call_result;
  object_ptr->u8_1c = item_ptr->u8_1c;
  thunk_FUN_0031dc64(frame.slot_200);
  cursor = FUN_0012614c(value2, result);
  if (cursor != 0)
  {
    call_result = FUN_0031dc64(frame.slot_200);
    FUN_00126d90(cursor + 0x10, call_result, value4);
    FUN_00127268(cursor + 4, (u32 *) (((u8 *) frame.slot_200) + 4), value4);
  }
  if ((value4->u8_7 & 6) == 6)
  {
    value4->u8_7 = value4->u8_7 & 0xf9;
  }
  return value4;
}
