/* GT PSP EBOOT 0x00107ca8 - leaf helper */
#include "b04_course_r2_00.h"
void *gen_b04_course_r2_00_00107ca8(u32 value, u32 value2)
{
  Frame_00107ca8 frame;
  u32 word;
  u32 data_word;
  u32 field_value;
  LocalView_b04_course_r2_00_00107ca8_ptr3 *object_ptr;
  u32 *aux_ptr;
  LocalView_b04_course_r2_00_00107ca8_ptr3 *item_ptr;
  item_ptr = (void *) frame.slot_50;
  FUN_002f0df4(item_ptr, value2, 0);
  object_ptr = (void *) frame.slot_90;
  do
  {
    word = item_ptr->u32_4;
    data_word = item_ptr->u32_8;
    field_value = item_ptr->u32_c;
    object_ptr->u32_0 = item_ptr->u32_0;
    item_ptr = ((void *) item_ptr) + 0x10;
    aux_ptr = ((void *) object_ptr) + 0x10;
    object_ptr->u32_4 = word;
    object_ptr->u32_8 = data_word;
    object_ptr->u32_c = field_value;
    object_ptr = (void *) aux_ptr;
  }
  while (((void *) item_ptr) != ((u32 *) (((u8 *) frame.slot_50) + 48)));
  *aux_ptr = item_ptr->u32_0;
  return FUN_0010792c(value, frame.slot_90, 0, 0);
}
