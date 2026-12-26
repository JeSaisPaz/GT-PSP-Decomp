/* GT PSP EBOOT 0x0041267c - leaf helper */
#include "p2_b16_00.h"
Arg0Object_382180 *gen_p2_b16_00_0041267c(Arg0Object_382180 *object, u32 *object2, u32 value3, u32 value4)
{
  Frame_0041267c frame;
  s32 state;
  u32 word;
  u32 value;
  u32 data_word;
  u32 *cursor;
  u32 field_value;
  u32 raw_word;
  while (1)
  {
    while (state = FUN_db9e_00211d54(value4, object, value3), state != 0)
    {
      object = ((void *) object) + 0x2c;
    }

    do
    {
      cursor = object2;
      object2 = (u32 *) (((u8 *) cursor) + (-44));
      state = FUN_7830_00211d54(value4, value3, object2);
    }
    while (state != 0);
    if (((void *) object2) <= ((void *) object))
      break;
    word = object->u32_0;
    value = object->u32_4;
    frame.slot_44 = object->u32_c;
    frame.slot_40 = object->u32_10;
    frame.slot_3c = object->u32_14;
    frame.slot_48 = object->u32_8;
    frame.slot_34 = object->u32_1c;
    frame.slot_30 = object->u32_20;
    frame.slot_2c = object->u32_24;
    frame.slot_38 = object->u32_18;
    frame.slot_28 = object->u32_28;
    data_word = cursor[-10];
    object->u32_0 = *object2;
    object->u32_4 = data_word;
    if ((&object->u32_8) != ((u32 *) (((u8 *) cursor) + (-36))))
    {
      raw_word = cursor[-8];
      field_value = cursor[-7];
      data_word = cursor[-6];
      object->u32_8 = cursor[-9];
      object->u32_14 = data_word;
      object->u32_c = raw_word;
      object->u32_10 = field_value;
    }
    if ((&object->u32_18) == ((u32 *) (((u8 *) cursor) + (-20))))
    {
      data_word = cursor[-1];
    }
    else
    {
      raw_word = cursor[-4];
      field_value = cursor[-3];
      data_word = cursor[-2];
      object->u32_18 = cursor[-5];
      object->u32_24 = data_word;
      object->u32_1c = raw_word;
      object->u32_20 = field_value;
      data_word = cursor[-1];
    }
    object->u32_28 = data_word;
    *object2 = word;
    cursor[-10] = value;
    if (((u32 *) (((u8 *) cursor) + (-36))) != (&frame.slot_48))
    {
      cursor[-9] = frame.slot_48;
      cursor[-6] = frame.slot_3c;
      cursor[-8] = frame.slot_44;
      cursor[-7] = frame.slot_40;
    }
    if (((u32 *) (((u8 *) cursor) + (-20))) != (&frame.slot_38))
    {
      cursor[-5] = frame.slot_38;
      cursor[-2] = frame.slot_2c;
      cursor[-4] = frame.slot_34;
      cursor[-3] = frame.slot_30;
    }
    object = ((void *) object) + 0x2c;
    cursor[-1] = frame.slot_28;
  }

  return object;
}
