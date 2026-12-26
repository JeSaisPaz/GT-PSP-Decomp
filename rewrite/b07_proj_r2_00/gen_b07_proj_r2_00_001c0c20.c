/* GT PSP EBOOT 0x001c0c20 - leaf helper */
#include "b07_proj_r2_00.h"
u32 gen_b07_proj_r2_00_001c0c20(u32 value, u32 value2, u32 *object3)
{
  Frame_001c0c20 frame;
  s32 *aux_ptr;
  u32 word;
  u32 data_word;
  u32 field_value;
  s32 raw_word;
  LocalView_b07_proj_r2_00_001c0c20_ptr2 *object_ptr;
  LocalView_b07_proj_r2_00_001c0c20_ptr3 *item_ptr;
  u32 *temp_ptr;
  (void) value;
  *object3 = 0;
  FUN_0030c204(frame.slot_50, value2, 1);
  aux_ptr = frame.slot_90;
  temp_ptr = frame.slot_50;
  do
  {
    item_ptr = (void *) temp_ptr;
    object_ptr = (void *) aux_ptr;
    word = item_ptr->u32_4;
    data_word = item_ptr->u32_8;
    field_value = item_ptr->u32_c;
    object_ptr->u32_0 = item_ptr->u32_0;
    temp_ptr = ((void *) item_ptr) + 0x10;
    object_ptr->u32_4 = word;
    object_ptr->u32_8 = data_word;
    object_ptr->u32_c = field_value;
    aux_ptr = (void *) (&object_ptr->u32_10);
  }
  while (temp_ptr != ((u32 *) (((u8 *) frame.slot_50) + 48)));
  word = *temp_ptr;
  data_word = item_ptr->u32_14;
  object_ptr->u32_18 = item_ptr->u32_18;
  object_ptr->u32_10 = word;
  object_ptr->u32_14 = data_word;
  raw_word = 0;
  if (frame.slot_90[0] == 0)
  {
    *object3 = frame.slot_90[4];
    raw_word = frame.slot_90[8];
  }
  return raw_word;
}
