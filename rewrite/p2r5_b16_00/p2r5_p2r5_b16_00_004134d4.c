/* GT PSP EBOOT 0x004134d4 - leaf helper */
#include "p2r5_b16_00.h"
void p2r5_p2r5_b16_00_004134d4(void *value, s32 value2, s32 value3, Arg3Object_918f63 *object4, Arg4Object_615e4f *object5)
{
  Frame_004134d4 frame;
  u32 offset;
  s32 state;
  u32 word;
  s32 result;
  LocalView_p2r5_b16_00_004134d4_ptr2 *object_ptr;
  LocalView_p2r5_b16_00_004134d4_ptr2 *item_ptr;
  s32 delta;
  u32 data_word;
  u32 field_value;
  delta = (value2 * 2) + 2;
  state = value2;
  result = value2;
  if (delta < value3)
  {
    while (1)
    {
      item_ptr = ((delta + (-1)) * 0x2c) + value;
      state = FUN_6016_00211d54(object5, (delta * 0x2c) + value, item_ptr);
      if (state == 0)
      {
        item_ptr = (delta * 0x2c) + value;
        state = delta;
      }
      else
      {
        state = delta + (-1);
      }
      word = item_ptr->u32_4;
      object_ptr = (result * 0x2c) + value;
      delta = (state * 2) + 2;
      object_ptr->u32_0 = item_ptr->u32_0;
      object_ptr->u32_4 = word;
      if ((&object_ptr->u32_8) != (&item_ptr->u32_8))
      {
        field_value = item_ptr->u32_8;
        data_word = item_ptr->u32_c;
        word = item_ptr->u32_10;
        object_ptr->u32_14 = item_ptr->u32_14;
        object_ptr->u32_c = data_word;
        object_ptr->u32_10 = word;
        object_ptr->u32_8 = field_value;
      }
      if ((&object_ptr->u32_18) == (&item_ptr->u32_18))
      {
        word = item_ptr->u32_28;
      }
      else
      {
        field_value = item_ptr->u32_18;
        data_word = item_ptr->u32_1c;
        word = item_ptr->u32_20;
        object_ptr->u32_24 = item_ptr->u32_24;
        object_ptr->u32_1c = data_word;
        object_ptr->u32_20 = word;
        object_ptr->u32_18 = field_value;
        word = item_ptr->u32_28;
      }
      object_ptr->u32_28 = word;
      if (value3 <= delta)
        break;
      result = state;
    }

  }
  result = state;
  if (value3 == delta)
  {
    result = delta + (-1);
    object_ptr = (result * 0x2c) + value;
    word = object_ptr->u32_4;
    item_ptr = (state * 0x2c) + value;
    item_ptr->u32_0 = object_ptr->u32_0;
    item_ptr->u32_4 = word;
    if ((&item_ptr->u32_8) != (&object_ptr->u32_8))
    {
      word = object_ptr->u32_8;
      field_value = object_ptr->u32_c;
      data_word = object_ptr->u32_10;
      item_ptr->u32_14 = object_ptr->u32_14;
      item_ptr->u32_8 = word;
      item_ptr->u32_c = field_value;
      item_ptr->u32_10 = data_word;
    }
    if (((LocalView_p2r5_b16_00_004134d4_ptr2 *) (((u8 *) item_ptr) + 24)) == ((LocalView_p2r5_b16_00_004134d4_ptr2 *) (((u8 *) object_ptr) + 24)))
    {
      word = object_ptr->u32_28;
    }
    else
    {
      word = object_ptr->u32_18;
      field_value = object_ptr->u32_1c;
      data_word = object_ptr->u32_20;
      item_ptr->u32_24 = object_ptr->u32_24;
      item_ptr->u32_18 = word;
      item_ptr->u32_1c = field_value;
      item_ptr->u32_20 = data_word;
      word = object_ptr->u32_28;
    }
    item_ptr->u32_28 = word;
  }
  frame.slot_98 = object4->f32_14;
  frame.slot_88 = object4->f32_24;
  frame.slot_8c = object4->f32_20;
  frame.slot_80 = object5->u32_0;
  frame.slot_70 = object5->u8_10;
  frame.slot_6f = object5->u8_11;
  frame.slot_7c = object5->u32_4;
  frame.slot_78 = object5->u32_8;
  frame.slot_74 = object5->u32_c;
  frame.slot_a0 = object4->f32_c;
  frame.slot_9c = object4->f32_10;
  frame.slot_90 = object4->f32_1c;
  frame.slot_a4 = object4->f32_8;
  frame.slot_94 = object4->f32_18;
  frame.slot_84 = object4->u32_28;
  frame.slot_ac = object4->u32_0;
  frame.slot_a8 = object4->u32_4;
  frame.slot_60 = object5->u32_20;
  frame.slot_50 = object5->u32_30;
  frame.slot_68 = object5->u32_18;
  frame.slot_64 = object5->u32_1c;
  frame.slot_58 = object5->u32_28;
  frame.slot_54 = object5->u32_2c;
  frame.slot_6c = object5->u32_14;
  frame.slot_5c = object5->u32_24;
  frame.slot_48 = object5->u32_38;
  frame.slot_4c = object5->u32_34;
  offset = (object5->u32_40 - object5->u32_3c) & 0xfffffff0;
  frame.slot_44 = 0;
  frame.slot_40 = 0;
  frame.slot_3c = 0;
  frame.slot_44 = FUN_2dd3_00257c20(offset, 4);
  frame.slot_3c = frame.slot_44 + offset;
  frame.slot_40 = frame.slot_44;
  frame.slot_40 = FUN_fix32c528_00411f9c(GT_LOAD_P(void, object5->voidptr_3c), GT_LOAD_P(void, object5->voidptr_40), frame.slot_44, frame.slot_af);
  frame.slot_38 = object5->u32_48;
  FUN_00412480(value, result, value2, &frame.slot_ac, &frame.slot_80);
  FUN_003f1b28(frame.slot_44, frame.slot_40, &frame.slot_b0);
  if (frame.slot_44 != 0)
  {
    thunk_FUN_00331254(frame.slot_44, ((frame.slot_3c - frame.slot_44) >> 4) << 4, 4);
  }
  return;
}
