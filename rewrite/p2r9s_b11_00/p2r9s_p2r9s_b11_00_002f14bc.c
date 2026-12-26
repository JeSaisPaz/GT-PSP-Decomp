/* GT PSP EBOOT 0x002f14bc - leaf helper */
#include "p2r9s_b11_00.h"
void p2r9s_p2r9s_b11_00_002f14bc(Arg0Object_93a9a1 *value, Arg1Object_d0ad12 *object2, u32 *object3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  Frame_002f14bc frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u16 word;
  u32 offset;
  u32 delta;
  u32 distance;
  u32 stride;
  u32 amount;
  u32 adjustment;
  u32 increment;
  LocalView_p2r9s_b11_00_002f14bc_ptr *object_ptr;
  s32 data_word;
  u32 field_value;
  LocalView_p2r9s_b11_00_002f14bc_tmp10 *item_ptr;
  u32 shift;
  void *aux_ptr;
  u32 raw_word;
  u32 *temp_ptr;
  if (value->s32_9c == 0)
  {
    return;
  }
  shift = value4;
  FUN_0043bbf0(frame.slot_40, 0);
  if (object3 != 0)
  {
    temp_ptr = (u32 *) (((u8 *) object3) + ((value4 * 7) * 4));
    if (object3 == temp_ptr)
    {
      word = value->u16_98;
      goto label_1;
    }
    do
    {
      field_value = *object3;
      offset = (((s32) ((__INTPTR_TYPE__) object3)) + 7U) & 3;
      delta = (((s32) ((__INTPTR_TYPE__) object3)) + 0xbU) & 3;
      distance = (((s32) ((__INTPTR_TYPE__) object3)) + 0xfU) & 3;
      stride = (((s32) ((__INTPTR_TYPE__) object3)) + 0x13U) & 3;
      amount = (((s32) ((__INTPTR_TYPE__) object3)) + 0x17U) & 3;
      adjustment = (((s32) ((__INTPTR_TYPE__) object3)) + 0x1bU) & 3;
      increment = ((u32) ((__UINTPTR_TYPE__) ((u32 *) (((u8 *) object3) + 4)))) & 3;
      value8 = ((((*((s32 *) ((((u8 *) object3) + 7U) - offset))) << ((3 - offset) * 8)) | (value8 & (((u32) (0xffffffffull >> ((offset + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - increment) * 8))))) | ((*((u32 *) ((((u8 *) object3) + 4) - increment))) >> (increment * 8));
      offset = ((u32) ((__UINTPTR_TYPE__) ((u32 *) (((u8 *) object3) + 8)))) & 3;
      raw_word = ((((*((s32 *) ((((u8 *) object3) + 0xbU) - delta))) << ((3 - delta) * 8)) | (raw_word & (((u32) (0xffffffffull >> ((delta + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - offset) * 8))))) | ((*((u32 *) ((((u8 *) object3) + 8) - offset))) >> (offset * 8));
      offset = ((u32) ((__UINTPTR_TYPE__) ((u32 *) (((u8 *) object3) + 12)))) & 3;
      value5 = ((((*((s32 *) ((((u8 *) object3) + 0xfU) - distance))) << ((3 - distance) * 8)) | (value5 & (((u32) (0xffffffffull >> ((distance + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - offset) * 8))))) | ((*((u32 *) ((((u8 *) object3) + 12) - offset))) >> (offset * 8));
      offset = ((u32) ((__UINTPTR_TYPE__) ((u32 *) (((u8 *) object3) + 16)))) & 3;
      value6 = ((((*((s32 *) ((((u8 *) object3) + 0x13U) - stride))) << ((3 - stride) * 8)) | (value6 & (((u32) (0xffffffffull >> ((stride + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - offset) * 8))))) | ((*((u32 *) ((((u8 *) object3) + 16) - offset))) >> (offset * 8));
      offset = ((u32) ((__UINTPTR_TYPE__) ((u32 *) (((u8 *) object3) + 20)))) & 3;
      value7 = ((((*((s32 *) ((((u8 *) object3) + 0x17U) - amount))) << ((3 - amount) * 8)) | (value7 & (((u32) (0xffffffffull >> ((amount + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - offset) * 8))))) | ((*((u32 *) (((u8 *) (((u8 *) object3) + 20)) - offset))) >> (offset * 8));
      offset = ((u32) ((__UINTPTR_TYPE__) ((u32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) object3)) + 24))))) & 3;
      shift = ((((*((s32 *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) object3)) + 0x1bU) - adjustment)))) << ((3 - adjustment) * 8)) | (shift & (((u32) (0xffffffffull >> ((adjustment + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - offset) * 8))))) | ((*((u32 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) (object3 + 6))) - offset)))) >> (offset * 8));
      object_ptr = ((void *) object2) + ((field_value * 6) * 4);
      object3 = object3 + 7;
      frame.slot_40[((s32) field_value) >> 5] = frame.slot_40[((s32) field_value) >> 5] | (1 << (field_value & 0x1f));
      object_ptr->u32_14 = shift;
      object_ptr->u32_0 = value8;
      object_ptr->u32_4 = raw_word;
      object_ptr->u32_8 = value5;
      object_ptr->u32_c = value6;
      object_ptr->u32_10 = value7;
    }
    while (temp_ptr != object3);
  }
  word = value->u16_98;
  label_1:
  item_ptr = (void *) GT_LOAD_P(void, value->voidptr_9c);

  aux_ptr = ((void *) item_ptr) + (((u32) word) * 0x80);
  if (item_ptr != aux_ptr)
  {
    shift = 0;
    do
    {
      data_word = ((s32) shift) >> 5;
      offset = shift & 0x1f;
      shift = shift + 1;
      if ((((frame.slot_40[data_word] >> offset) ^ 1) & 1) != 0)
      {
        object2->f32_0 = GenBitsF32((u32) item_ptr->u32_50);
        object2->f32_4 = GenBitsF32((u32) item_ptr->u32_54);
        object2->f32_8 = GenBitsF32((u32) item_ptr->u32_58);
        object2->f32_c = GenBitsF32((u32) item_ptr->u32_5c);
        object2->f32_10 = GenBitsF32((u32) item_ptr->u32_60);
        object2->f32_14 = GenBitsF32((u32) item_ptr->u32_64);
      }
      item_ptr = ((void *) item_ptr) + 0x80;
      object2 = ((void *) object2) + 0x18;
    }
    while (aux_ptr != item_ptr);
  }
  return;
}
