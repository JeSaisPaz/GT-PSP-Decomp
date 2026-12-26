/* GT PSP EBOOT 0x0044743c - leaf helper */
#include "p3_v10_r8u_t08.h"
u32 *p3v10_p3_v10_r8u_t08_0044743c(Arg0Object_e295ef *value, u32 *object2, u32 *object3)
{
  Frame_0044743c frame;
  s32 state;
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  LocalView_p3_v10_r8u_t08_0044743c_ptr *object_ptr;
  LocalView_p3_v10_r8u_t08_0044743c_ptr *item_ptr;
  s32 offset;
  state = ((s32) ((u32) (((((u8 *) GT_LOAD_P(void, value->ptr_4)) - ((u8 *) object3))) >> 3) * 0xaaaaaaabu));
  item_ptr = (void *) object2;
  if (0 < state)
  {
    offset = 0;
    object_ptr = (void *) object3;
    do
    {
      word = object_ptr->u32_4;
      data_word = object_ptr->u32_8;
      field_value = object_ptr->u32_c;
      raw_word = object_ptr->u32_10;
      bits = object_ptr->u32_14;
      offset = offset + 1;
      item_ptr->u32_0 = object_ptr->u32_0;
      object_ptr = ((void *) object_ptr) + 0x18;
      item_ptr->u32_4 = word;
      item_ptr->u32_8 = data_word;
      item_ptr->u32_c = field_value;
      item_ptr->u32_10 = raw_word;
      item_ptr->u32_14 = bits;
      item_ptr = ((void *) item_ptr) + 0x18;
    }
    while (state != offset);
  }
  FUN_0044742c(item_ptr, GT_LOAD_P(void, value->ptr_4), frame.slot_20);
  GT_STORE_P(value->ptr_4 , ((u8 *) GT_LOAD_P(void, value->ptr_4)) - ((((u8 *) object3) - ((u8 *) object2)) & 0xfffffff8U));
  return object2;
}
