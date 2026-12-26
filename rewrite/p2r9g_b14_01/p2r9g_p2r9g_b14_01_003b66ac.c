/* GT PSP EBOOT 0x003b66ac - leaf helper */
#include "p2r9g_b14_01.h"
u32 *p2r9g_p2r9g_b14_01_003b66ac(Arg0Object_e295ef *value, u32 *object2, u32 *object3)
{
  Frame_003b66ac frame;
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  u32 token;
  LocalView_p2r9g_b14_01_003b66ac_ptr *object_ptr;
  LocalView_p2r9g_b14_01_003b66ac_ptr *item_ptr;
  s32 offset;
  s32 state;
  state = (value->s32_4 - ((s32) ((__INTPTR_TYPE__) object3))) >> 5;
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
      code_word = object_ptr->u32_18;
      token = object_ptr->u32_1c;
      offset = offset + 1;
      item_ptr->u32_0 = object_ptr->u32_0;
      object_ptr = ((void *) object_ptr) + 0x20;
      item_ptr->u32_4 = word;
      item_ptr->u32_8 = data_word;
      item_ptr->u32_c = field_value;
      item_ptr->u32_10 = raw_word;
      item_ptr->u32_14 = bits;
      item_ptr->u32_18 = code_word;
      item_ptr->u32_1c = token;
      item_ptr = ((void *) item_ptr) + 0x20;
    }
    while (state != offset);
  }
  FUN_003b669c(item_ptr, value->u32_4, frame.slot_20);
  value->u32_4 = value->s32_4 - ((((u8 *) object3) - ((u8 *) object2)) & 0xffffffe0U);
  return object2;
}
