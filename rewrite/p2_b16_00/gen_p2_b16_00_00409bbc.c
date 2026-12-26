/* GT PSP EBOOT 0x00409bbc - leaf helper */
#include "p2_b16_00.h"
void *gen_p2_b16_00_00409bbc(Arg0Object_1422df *value, void *value2, void *value3)
{
  u8 *value3_bytes = (u8 *) value3;
  Frame_00409bbc frame;
  LocalView_p2_b16_00_00409bbc_tmp *object_ptr;
  LocalView_p2_b16_00_00409bbc_tmp *item_ptr;
  s32 offset;
  s32 state;
  state = (GT_LOAD_P(u8, value->ptr_4) - value3_bytes) >> 5;
  object_ptr = value2;
  if (0 < state)
  {
    offset = 0;
    item_ptr = value3;
    do
    {
      offset = offset + 1;
      if (item_ptr != object_ptr)
      {
        FUN_001601c4(object_ptr, item_ptr);
        object_ptr->u32_10 = item_ptr->u32_10;
      }
      item_ptr = ((void *) item_ptr) + 0x20;
      object_ptr = ((void *) object_ptr) + 0x20;
    }
    while (state != offset);
  }
  FUN_00409870(object_ptr, GT_LOAD_P(u8, value->ptr_4), frame.slot_40);
  GT_STORE_P(value->ptr_4 , GT_LOAD_P(u8, value->ptr_4) - ((value3_bytes - ((u8 *) value2)) & 0xffffffe0U));
  return value2;
}
