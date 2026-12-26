/* GT PSP EBOOT 0x00385338 - leaf helper */
#include "p2r9g_b14_00.h"
u32 *p2r9g_p2r9g_b14_00_00385338(Arg0Object_e295ef *value, u32 *object2, u32 *object3)
{
  Frame_00385338 frame;
  u32 word;
  u32 data_word;
  u32 field_value;
  LocalView_p2r9g_b14_00_00385338_ptr2 *object_ptr;
  LocalView_p2r9g_b14_00_00385338_ptr2 *item_ptr;
  s32 offset;
  s32 state;
  state = (value->s32_4 - ((s32) ((__INTPTR_TYPE__) object3))) >> 4;
  object_ptr = (void *) object2;
  if (0 < state)
  {
    offset = 0;
    item_ptr = (void *) object3;
    do
    {
      word = item_ptr->u32_4;
      data_word = item_ptr->u32_8;
      field_value = item_ptr->u32_c;
      offset = offset + 1;
      object_ptr->u32_0 = item_ptr->u32_0;
      item_ptr = ((void *) item_ptr) + 0x10;
      object_ptr->u32_4 = word;
      object_ptr->u32_8 = data_word;
      object_ptr->u32_c = field_value;
      object_ptr = ((void *) object_ptr) + 0x10;
    }
    while (state != offset);
  }
  FUN_00385328(object_ptr, value->u32_4, frame.slot_20);
  value->u32_4 = value->s32_4 - ((((u8 *) object3) - ((u8 *) object2)) & 0xfffffff0U);
  return object2;
}
