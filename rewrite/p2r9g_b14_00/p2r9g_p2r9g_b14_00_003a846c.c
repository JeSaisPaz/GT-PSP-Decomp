/* GT PSP EBOOT 0x003a846c - leaf helper */
#include "p2r9g_b14_00.h"
u32 *p2r9g_p2r9g_b14_00_003a846c(Arg0Object_e295ef *value, u32 *object2, u32 *object3)
{
  Frame_003a846c frame;
  LocalView_p2r9g_b14_00_003a846c_ptr *object_ptr;
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  LocalView_p2r9g_b14_00_003a846c_ptr2 *item_ptr;
  LocalView_p2r9g_b14_00_003a846c_ptr3 *node_ptr;
  s32 offset;
  s32 state;
  state = (value->s32_4 - ((s32) ((__INTPTR_TYPE__) object3))) >> 5;
  node_ptr = (void *) object2;
  if (0 < state)
  {
    offset = 0;
    item_ptr = (void *) object3;
    do
    {
      word = item_ptr->u32_4;
      data_word = item_ptr->u32_8;
      field_value = item_ptr->u32_c;
      raw_word = item_ptr->u32_10;
      bits = item_ptr->u32_14;
      code_word = item_ptr->u32_18;
      node_ptr->u32_0 = item_ptr->u32_0;
      offset = offset + 1;
      node_ptr->u32_4 = word;
      node_ptr->u32_8 = data_word;
      node_ptr->u32_c = field_value;
      node_ptr->u32_10 = raw_word;
      node_ptr->u32_14 = bits;
      node_ptr->u32_18 = code_word;
      object_ptr = ((void *) item_ptr) + 0x1c;
      item_ptr = ((void *) item_ptr) + 0x20;
      node_ptr->u8_1c = object_ptr->u8_0;
      node_ptr = ((void *) node_ptr) + 0x20;
    }
    while (state != offset);
  }
  FUN_003a845c(node_ptr, value->u32_4, frame.slot_20);
  value->u32_4 = value->s32_4 - ((((u8 *) object3) - ((u8 *) object2)) & 0xffffffe0U);
  return object2;
}
