/* GT PSP EBOOT 0x0031f454 - leaf helper */
#include "p2r9s_b12_00.h"
u32 *p2r9s_p2r9s_b12_00_0031f454(u32 *object, Arg1Object_e1de2a *value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9)
{
  Frame_0031f454 frame;
  u16 word;
  u16 value;
  u16 data_word;
  u8 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  s32 state;
  LocalView_p2r9s_b12_00_0031f454_ptr *object_ptr;
  LocalView_p2r9s_b12_00_0031f454_ptr2 *item_ptr;
  LocalView_p2r9s_b12_00_0031f454_ptr3 *node_ptr;
  LocalView_p2r9s_b12_00_0031f454_ptr4 *record_ptr;
  if (GT_LOAD_P(void, value2->voidptr_4) == 0)
  {
    FUN_0031d5b8(&frame.slot_3d2, 0, 0, 0, 0);
  }
  else
  {
    GT_LOAD_FN(Vcall_0031f454_1, GT_LOAD_P(Vtable_0031f454_obj1, ((LocalView_p2r9s_b12_00_0031f454_obj1 *) GT_LOAD_P(void, value2->voidptr_4))->ptr_0)->ptr_8)(frame.slot_1f0, ((LocalView_p2r9s_b12_00_0031f454_obj1 *) GT_LOAD_P(void, value2->voidptr_4)), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9);
    object_ptr = (void *) (&frame.slot_2e4);
    record_ptr = (void *) frame.slot_1f0;
    do
    {
      node_ptr = (void *) record_ptr;
      item_ptr = (void *) object_ptr;
      raw_word = node_ptr->u32_4;
      bits = node_ptr->u32_8;
      code_word = node_ptr->u32_c;
      item_ptr->u32_0 = node_ptr->u32_0;
      record_ptr = (void *) (&node_ptr->u32_10);
      item_ptr->u32_4 = raw_word;
      item_ptr->u32_8 = bits;
      item_ptr->u32_c = code_word;
      object_ptr = (void *) (&item_ptr->u32_10);
    }
    while (((void *) record_ptr) != ((u32 *) (((u8 *) frame.slot_1f0) + 224)));
    raw_word = node_ptr->u32_14;
    bits = node_ptr->u32_18;
    item_ptr->u32_10 = record_ptr->u32_0;
    item_ptr->u32_14 = raw_word;
    item_ptr->u32_18 = bits;
    state = value2->s32_8;
    item_ptr->u8_1c = node_ptr->u8_1c;
    if (state == 0)
    {
      object_ptr = (void *) object;
      record_ptr = (void *) (&frame.slot_2e4);
      if ((((u32) ((__UINTPTR_TYPE__) object)) & 3) != 0)
      {
        do
        {
          node_ptr = (void *) record_ptr;
          item_ptr = (void *) object_ptr;
          word = node_ptr->u16_2;
          value = node_ptr->u16_4;
          data_word = node_ptr->u16_6;
          item_ptr->u16_0 = node_ptr->u16_0;
          record_ptr = (void *) (&node_ptr->u32_8);
          item_ptr->u16_2 = word;
          item_ptr->u16_4 = value;
          item_ptr->u16_6 = data_word;
          object_ptr = (void *) (&item_ptr->u16_8);
        }
        while (((void *) record_ptr) != frame.slot_1fc);
        field_value = node_ptr->u8_c;
        item_ptr->u32_8 = record_ptr->u32_0;
        item_ptr->u8_c = field_value;
        return object;
      }
      do
      {
        node_ptr = (void *) record_ptr;
        raw_word = node_ptr->u32_4;
        bits = node_ptr->u32_8;
        code_word = node_ptr->u32_c;
        object_ptr->u32_0 = node_ptr->u32_0;
        record_ptr = (void *) (&node_ptr->u32_10);
        item_ptr = ((void *) object_ptr) + 0x10;
        object_ptr->u32_4 = raw_word;
        object_ptr->u32_8 = bits;
        object_ptr->u32_c = code_word;
        object_ptr = (void *) item_ptr;
      }
      while (((void *) record_ptr) != frame.slot_204);
      field_value = node_ptr->u8_1c;
      goto label_1;
    }
    FUN_3e18_0031ee94(frame.slot_100, &frame.slot_2e4, gt_ptr_from_u32(*((u32 *) (((void *) value2) + 8))));
    object_ptr = (void *) (&frame.slot_4c0);
    record_ptr = (void *) frame.slot_100;
    do
    {
      node_ptr = (void *) record_ptr;
      item_ptr = (void *) object_ptr;
      raw_word = node_ptr->u32_4;
      bits = node_ptr->u32_8;
      code_word = node_ptr->u32_c;
      item_ptr->u32_0 = node_ptr->u32_0;
      record_ptr = (LocalView_p2r9s_b12_00_0031f454_ptr4 *) (((u8 *) node_ptr) + 16);
      item_ptr->u32_4 = raw_word;
      item_ptr->u32_8 = bits;
      item_ptr->u32_c = code_word;
      object_ptr = (LocalView_p2r9s_b12_00_0031f454_ptr *) (((u8 *) item_ptr) + 16);
    }
    while (((void *) record_ptr) != ((u32 *) (((u8 *) frame.slot_100) + 224)));
    raw_word = node_ptr->u32_14;
    bits = node_ptr->u32_18;
    item_ptr->u32_10 = record_ptr->u32_0;
    item_ptr->u32_14 = raw_word;
    item_ptr->u32_18 = bits;
    item_ptr->u8_1c = node_ptr->u8_1c;
    object_ptr = (void *) (&frame.slot_4c0);
    record_ptr = (void *) (&frame.slot_3d2);
    if ((((u32) ((__UINTPTR_TYPE__) (&frame.slot_3d2))) & 2) == 0)
    {
      do
      {
        node_ptr = (void *) record_ptr;
        item_ptr = (void *) object_ptr;
        raw_word = item_ptr->u32_4;
        bits = item_ptr->u32_8;
        code_word = item_ptr->u32_c;
        node_ptr->u32_0 = item_ptr->u32_0;
        object_ptr = (LocalView_p2r9s_b12_00_0031f454_ptr *) (((u8 *) item_ptr) + 16);
        node_ptr->u32_4 = raw_word;
        node_ptr->u32_8 = bits;
        node_ptr->u32_c = code_word;
        record_ptr = (LocalView_p2r9s_b12_00_0031f454_ptr4 *) (((u8 *) node_ptr) + 16);
      }
      while (((void *) object_ptr) != frame.slot_3e0);
      raw_word = item_ptr->u32_14;
      bits = item_ptr->u32_18;
      node_ptr->u32_10 = object_ptr->u32_0;
      node_ptr->u32_14 = raw_word;
      node_ptr->u32_18 = bits;
      node_ptr->u8_1c = item_ptr->u8_1c;
    }
    else
    {
      object_ptr = (void *) (&frame.slot_4c0);
      do
      {
        node_ptr = (void *) record_ptr;
        item_ptr = (void *) object_ptr;
        word = item_ptr->u16_2;
        value = item_ptr->u16_4;
        data_word = item_ptr->u16_6;
        node_ptr->u16_0 = item_ptr->u16_0;
        object_ptr = (LocalView_p2r9s_b12_00_0031f454_ptr *) (((u8 *) item_ptr) + 8);
        node_ptr->u16_2 = word;
        node_ptr->u16_4 = value;
        node_ptr->u16_6 = data_word;
        record_ptr = (LocalView_p2r9s_b12_00_0031f454_ptr4 *) (((u8 *) node_ptr) + 8);
      }
      while (((void *) object_ptr) != (&frame.slot_3d8));
      node_ptr->u32_8 = object_ptr->u32_0;
      node_ptr->u8_c = item_ptr->u8_c;
    }
  }
  object_ptr = (void *) object;
  record_ptr = (void *) (&frame.slot_3d2);
  if (((((u32) ((__UINTPTR_TYPE__) (&frame.slot_3d2))) | ((u32) ((__UINTPTR_TYPE__) object))) & 3) != 0)
  {
    do
    {
      node_ptr = (void *) record_ptr;
      item_ptr = (void *) object_ptr;
      word = node_ptr->u16_2;
      value = node_ptr->u16_4;
      data_word = node_ptr->u16_6;
      item_ptr->u16_0 = node_ptr->u16_0;
      record_ptr = (LocalView_p2r9s_b12_00_0031f454_ptr4 *) (((u8 *) node_ptr) + 8);
      item_ptr->u16_2 = word;
      item_ptr->u16_4 = value;
      item_ptr->u16_6 = data_word;
      object_ptr = (LocalView_p2r9s_b12_00_0031f454_ptr *) (((u8 *) item_ptr) + 8);
    }
    while (((void *) record_ptr) != (&frame.slot_2ea));
    word = record_ptr->u16_0;
    value = node_ptr->u16_a;
    item_ptr->u8_c = node_ptr->u8_c;
    item_ptr->u16_8 = word;
    item_ptr->u16_a = value;
    return object;
  }
  do
  {
    node_ptr = (void *) record_ptr;
    raw_word = node_ptr->u32_4;
    bits = node_ptr->u32_8;
    code_word = node_ptr->u32_c;
    object_ptr->u32_0 = node_ptr->u32_0;
    record_ptr = (LocalView_p2r9s_b12_00_0031f454_ptr4 *) (((u8 *) node_ptr) + 16);
    item_ptr = (LocalView_p2r9s_b12_00_0031f454_ptr2 *) (((u8 *) object_ptr) + 16);
    object_ptr->u32_4 = raw_word;
    object_ptr->u32_8 = bits;
    object_ptr->u32_c = code_word;
    object_ptr = (void *) item_ptr;
  }
  while (((void *) record_ptr) != frame.slot_2f2);
  field_value = node_ptr->u8_1c;
  label_1:
  raw_word = record_ptr->u32_0;

  bits = record_ptr->u32_4;
  code_word = record_ptr->u32_8;
  item_ptr->u8_c = field_value;
  item_ptr->u32_0 = raw_word;
  item_ptr->u32_4 = bits;
  item_ptr->u32_8 = code_word;
  return object;
}
