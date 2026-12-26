/* GT PSP EBOOT 0x00445b00 - leaf helper */
#include "p3_v10_r8u_t07.h"
u16 *p3v10_p3_v10_r8u_t07_00445b00(Arg0Object_e295ef *value, u16 *object2, u16 *object3)
{
  Frame_00445b00 frame;
  u16 word;
  u16 data_word;
  u16 field_value;
  LocalView_p3_v10_r8u_t07_00445b00_ptr2 *object_ptr;
  LocalView_p3_v10_r8u_t07_00445b00_ptr2 *item_ptr;
  s32 offset;
  s32 state;
  state = ((((u8 *) GT_LOAD_P(void, value->ptr_4)) - ((u8 *) object3))) >> 3;
  object_ptr = (void *) object2;
  if (0 < state)
  {
    offset = 0;
    item_ptr = (void *) object3;
    do
    {
      word = item_ptr->u16_2;
      data_word = item_ptr->u16_4;
      field_value = item_ptr->u16_6;
      offset = offset + 1;
      object_ptr->u16_0 = item_ptr->u16_0;
      item_ptr = ((void *) item_ptr) + 8;
      object_ptr->u16_2 = word;
      object_ptr->u16_4 = data_word;
      object_ptr->u16_6 = field_value;
      object_ptr = ((void *) object_ptr) + 8;
    }
    while (state != offset);
  }
  FUN_004430f4(object_ptr, GT_LOAD_P(void, value->ptr_4), frame.slot_20);
  GT_STORE_P(value->ptr_4 , ((u8 *) GT_LOAD_P(void, value->ptr_4)) - ((((u8 *) object3) - ((u8 *) object2)) & 0xfffffff8U));
  return object2;
}
