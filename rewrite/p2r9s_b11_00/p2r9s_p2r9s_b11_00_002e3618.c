/* GT PSP EBOOT 0x002e3618 - leaf helper */
#include "p2r9s_b11_00.h"
void *p2r9s_p2r9s_b11_00_002e3618(void *value, u32 value2, s32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  Frame_002e3618 frame;
  u8 word;
  LocalView_p2r9s_b11_00_002e3618_ptr *object_ptr;
  LocalView_p2r9s_b11_00_002e3618_tmp *item_ptr;
  u32 result;
  LocalView_p2r9s_b11_00_002e3618_tmp3 *node_ptr;
  LocalView_p2r9s_b11_00_002e3618_tmp4 *record_ptr;
  s32 offset;
  s32 delta;
  s32 distance;
  s32 stride;
  GT_STORE_P(frame.slot_3c , (void *) value);
  frame.slot_38 = value2;
  frame.slot_34 = value4;
  object_ptr = (void *) fn_str_findwave_002d7e98(value3, value4, &frame.slot_40);
  if (object_ptr == 0)
  {
    return 0;
  }
  stride = 0;
  distance = 1;
  if ((object_ptr->u32_0 & 1) == 0)
  {
    if (((s8) object_ptr->u32_8) == '\x04')
    {
      frame.slot_80 = (s32) object_ptr->s8_9;
      offset = 1;
    }
    else
    {
      frame.slot_80 = (s32) object_ptr->s8_9;
      offset = frame.slot_80;
    }
  }
  else
  {
    frame.slot_80 = 1;
    stride = 1;
    distance = 0;
    offset = (s32) object_ptr->s8_9;
  }
  node_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b11_00_002e3618_tmp, frame.slot_3c)->voidptr_10);
  frame.slot_a0 = node_ptr->u32_8;
  frame.slot_98 = value6 | 0x8000000;
  if (((s32) value6) < 0x80)
  {
    if (((s32) value6) < 1)
    {
      frame.slot_98 = 0;
    }
    else
    {
      frame.slot_98 = ((value3 << 0x10) | value6) | 0x4000000;
    }
  }
  frame.slot_8c = (s32) node_ptr->s16_20;
  frame.slot_88 = (s32) ((s8) object_ptr->u32_8);
  frame.slot_7c = object_ptr->u32_10;
  frame.slot_78 = object_ptr->u32_14;
  frame.slot_70 = object_ptr->u32_1c;
  frame.slot_6c = object_ptr->u32_20;
  frame.slot_68 = object_ptr->u32_24;
  frame.slot_64 = object_ptr->u32_28;
  frame.slot_60 = 0;
  frame.slot_5c = object_ptr->u32_2c;
  frame.slot_58 = frame.slot_40;
  frame.slot_54 = (s32) node_ptr->s16_22;
  if ((node_ptr->u8_11 & 0x10) == 0)
  {
    word = node_ptr->u8_11;
  }
  else
  {
    frame.slot_68 = 0;
    word = node_ptr->u8_11;
    frame.slot_64 = frame.slot_6c;
  }
  if ((word & 0x20) == 0)
  {
    word = node_ptr->u8_11;
  }
  else
  {
    frame.slot_64 = 0xffffffff;
    frame.slot_68 = 0xffffffff;
    word = node_ptr->u8_11;
  }
  frame.slot_50 = (word & 0x7f) >> 6;
  frame.slot_9c = value5;
  frame.slot_94 = value7;
  frame.slot_90 = value8;
  item_ptr = (void *) fn_sgxport_002e30c0(GT_LOAD_P(LocalView_p2r9s_b11_00_002e3618_tmp, frame.slot_3c), frame.slot_38, value3, offset, &frame.slot_a0);
  node_ptr = 0;
  if (item_ptr != 0)
  {
    node_ptr = 0;
    item_ptr->u32_3c = frame.slot_70;
    if (0 < offset)
    {
      record_ptr = ((void *) item_ptr) + 0x30;
      delta = 0;
      do
      {
        frame.slot_74 = ((u32 *) object_ptr)[(__UINTPTR_TYPE__) (((void *) node_ptr) + 0xc)];
        offset = offset + (-1);
        node_ptr = ((void *) node_ptr) + stride;
        frame.slot_84 = delta;
        FUN_6fa3_002eb874((s32) record_ptr->s16_8, 0, &frame.slot_a0, 0);
        FUN_002eb874((s32) record_ptr->s16_8, 7, 0, 0);
        record_ptr = ((void *) record_ptr) + 2;
        delta = delta + distance;
      }
      while (offset != 0);
    }
    item_ptr->s16_48 = (s16) object_ptr->u32_18;
    item_ptr->u16_4a = object_ptr->u16_1a;
    item_ptr->s16_4c = (s16) (((s32) (object_ptr->u32_c << 0xc)) / 0xac44);
    if ((object_ptr->u32_0 & 4) != 0)
    {
      result = fn_str_getwavemarkertop_002d8ec4(value3, frame.slot_34, ((void *) item_ptr) + 0x30);
      item_ptr->u32_2c = result;
    }
    item_ptr->u32_54 = frame.slot_68;
    GT_STORE_P(item_ptr->ptr_28 , (void *) object_ptr);
    item_ptr->u32_58 = frame.slot_64;
    node_ptr = (void *) item_ptr;
  }
  return node_ptr;
}
