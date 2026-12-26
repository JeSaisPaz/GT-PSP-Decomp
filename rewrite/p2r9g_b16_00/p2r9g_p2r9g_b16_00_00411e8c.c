/* GT PSP EBOOT 0x00411e8c - leaf helper */
#include "p2r9g_b16_00.h"
u32 *p2r9g_p2r9g_b16_00_00411e8c(Arg0Object_e295ef *value, u32 *object2, u32 *object3)
{
  Frame_00411e8c frame;
  s32 state;
  u32 word;
  LocalView_p2r9g_b16_00_00411e8c_ptr2 *object_ptr;
  LocalView_p2r9g_b16_00_00411e8c_ptr2 *item_ptr;
  s32 offset;
  u32 data_word;
  u32 field_value;
  state = ((s32) ((u32) ((value->s32_4 - ((s32) ((__INTPTR_TYPE__) object3))) >> 2) * 0xba2e8ba3u));
  object_ptr = (void *) object2;
  if (0 < state)
  {
    offset = 0;
    item_ptr = (void *) object3;
    do
    {
      word = item_ptr->u32_4;
      offset = offset + 1;
      object_ptr->u32_0 = item_ptr->u32_0;
      object_ptr->u32_4 = word;
      if ((&object_ptr->u32_8) != (&item_ptr->u32_8))
      {
        word = item_ptr->u32_8;
        field_value = item_ptr->u32_c;
        data_word = item_ptr->u32_10;
        object_ptr->u32_14 = item_ptr->u32_14;
        object_ptr->u32_8 = word;
        object_ptr->u32_c = field_value;
        object_ptr->u32_10 = data_word;
      }
      if ((&object_ptr->u32_18) == (&item_ptr->u32_18))
      {
        word = item_ptr->u32_28;
      }
      else
      {
        word = item_ptr->u32_18;
        field_value = item_ptr->u32_1c;
        data_word = item_ptr->u32_20;
        object_ptr->u32_24 = item_ptr->u32_24;
        object_ptr->u32_18 = word;
        object_ptr->u32_1c = field_value;
        object_ptr->u32_20 = data_word;
        word = item_ptr->u32_28;
      }
      item_ptr = ((void *) item_ptr) + 0x2c;
      object_ptr->u32_28 = word;
      object_ptr = ((void *) object_ptr) + 0x2c;
    }
    while (offset != state);
  }
  FUN_00411e7c(object_ptr, value->u32_4, frame.slot_20);
  value->u32_4 = value->s32_4 - ((((u8 *) object3) - ((u8 *) object2)) & 0xfffffffcU);
  return object2;
}
