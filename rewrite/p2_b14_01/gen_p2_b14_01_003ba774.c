/* GT PSP EBOOT 0x003ba774 - leaf helper */
#include "p2_b14_01.h"
void *gen_p2_b14_01_003ba774(Arg0Object_1422df *value, void *value2, void *value3)
{
  u8 *value3_bytes = (u8 *) value3;
  Frame_003ba774 frame;
  u32 word;
  u32 data_word;
  LocalView_p2_b14_01_003ba774_tmp4 *object_ptr;
  LocalView_p2_b14_01_003ba774_tmp4 *item_ptr;
  s32 offset;
  s32 state;
  state = (GT_LOAD_P(u8, value->ptr_4) - value3_bytes) >> 4;
  object_ptr = value2;
  if (0 < state)
  {
    offset = 0;
    item_ptr = value3;
    do
    {
      FUN_6c6e_003917d8(object_ptr, item_ptr);
      word = item_ptr->u32_8;
      data_word = item_ptr->u32_c;
      offset = offset + 1;
      object_ptr->u32_4 = item_ptr->u32_4;
      item_ptr = ((void *) item_ptr) + 0x10;
      object_ptr->u32_8 = word;
      object_ptr->u32_c = data_word;
      object_ptr = ((void *) object_ptr) + 0x10;
    }
    while (state != offset);
  }
  FUN_003ba6f0(object_ptr, GT_LOAD_P(u8, value->ptr_4), frame.slot_40);
  GT_STORE_P(value->ptr_4 , GT_LOAD_P(u8, value->ptr_4) - ((value3_bytes - ((u8 *) value2)) & 0xfffffff0U));
  return value2;
}
