/* GT PSP EBOOT 0x0032eb5c - leaf helper */
#include "p2r9s_b12_00.h"
Arg0Object_cbb241 *p2r9s_p2r9s_b12_00_0032eb5c(Arg0Object_cbb241 *object, Arg1Object_46030c *value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9)
{
  Frame_0032eb5c frame;
  u8 word;
  u16 value;
  u16 data_word;
  u32 *aux_ptr;
  u16 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  LocalView_p2r9s_b12_00_0032eb5c_ptr2 *object_ptr;
  LocalView_p2r9s_b12_00_0032eb5c_ptr3 *item_ptr;
  LocalView_p2r9s_b12_00_0032eb5c_ptr4 *node_ptr;
  if (GT_LOAD_P(void, value2->voidptr_4) == 0)
  {
    FUN_0031d5b8(object, 0, 0, 0, 0);
  }
  else
  {
    GT_LOAD_FN(Vcall_0032eb5c_1, GT_LOAD_P(Vtable_0032eb5c_obj1, ((LocalView_p2r9s_b12_00_0032eb5c_obj1 *) GT_LOAD_P(void, value2->voidptr_4))->ptr_0)->ptr_8)(&frame.slot_1f0, ((LocalView_p2r9s_b12_00_0032eb5c_obj1 *) GT_LOAD_P(void, value2->voidptr_4)), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9);
    aux_ptr = &frame.slot_2e2;
    node_ptr = (void *) (&frame.slot_1f0);
    if ((((u32) ((__UINTPTR_TYPE__) (&frame.slot_2e2))) & 2) == 0)
    {
      do
      {
        item_ptr = (void *) node_ptr;
        object_ptr = (void *) aux_ptr;
        raw_word = item_ptr->u32_4;
        bits = item_ptr->u32_8;
        code_word = item_ptr->u32_c;
        object_ptr->u32_0 = item_ptr->u32_0;
        node_ptr = ((void *) item_ptr) + 0x10;
        object_ptr->u32_4 = raw_word;
        object_ptr->u32_8 = bits;
        object_ptr->u32_c = code_word;
        aux_ptr = &object_ptr->u32_10;
      }
      while (((void *) node_ptr) != ((u32 *) (((u8 *) frame.slot_1e8) + 216)));
      raw_word = item_ptr->u32_14;
      bits = item_ptr->u32_18;
      object_ptr->u32_10 = node_ptr->u32_0;
      object_ptr->u32_14 = raw_word;
      object_ptr->u32_18 = bits;
      object_ptr->u8_1c = item_ptr->u8_1c;
    }
    else
    {
      do
      {
        item_ptr = (void *) node_ptr;
        object_ptr = (void *) aux_ptr;
        field_value = item_ptr->u16_2;
        value = item_ptr->u16_4;
        data_word = item_ptr->u16_6;
        object_ptr->u16_0 = item_ptr->u16_0;
        node_ptr = (void *) (&item_ptr->u32_8);
        object_ptr->u16_2 = field_value;
        object_ptr->u16_4 = value;
        object_ptr->u16_6 = data_word;
        aux_ptr = (void *) (&object_ptr->u16_8);
      }
      while (((void *) node_ptr) != ((u32 *) (((u8 *) frame.slot_1e8) + 224)));
      field_value = item_ptr->u16_a;
      object_ptr->u16_8 = node_ptr->u16_0;
      object_ptr->u16_a = field_value;
      object_ptr->u8_c = item_ptr->u8_c;
    }
    FUN_0031ee94(frame.slot_100, &frame.slot_2e2, GT_LOAD_P(u32, value2->ptr_8));
    aux_ptr = &frame.slot_3d0;
    node_ptr = (void *) frame.slot_100;
    do
    {
      item_ptr = (void *) node_ptr;
      object_ptr = (void *) aux_ptr;
      raw_word = item_ptr->u32_4;
      bits = item_ptr->u32_8;
      code_word = item_ptr->u32_c;
      object_ptr->u32_0 = item_ptr->u32_0;
      node_ptr = ((void *) item_ptr) + 0x10;
      object_ptr->u32_4 = raw_word;
      object_ptr->u32_8 = bits;
      object_ptr->u32_c = code_word;
      aux_ptr = &object_ptr->u32_10;
    }
    while (((void *) node_ptr) != ((u32 *) (((u8 *) frame.slot_100) + 224)));
    raw_word = item_ptr->u32_14;
    bits = item_ptr->u32_18;
    object_ptr->u32_10 = node_ptr->u32_0;
    object_ptr->u32_14 = raw_word;
    object_ptr->u32_18 = bits;
    object_ptr->u8_1c = item_ptr->u8_1c;
    aux_ptr = (void *) object;
    node_ptr = (void *) (&frame.slot_3d0);
    if ((((u32) ((__UINTPTR_TYPE__) object)) & 3) == 0)
    {
      do
      {
        item_ptr = (void *) node_ptr;
        object_ptr = (void *) aux_ptr;
        raw_word = item_ptr->u32_4;
        bits = item_ptr->u32_8;
        code_word = item_ptr->u32_c;
        object_ptr->u32_0 = item_ptr->u32_0;
        node_ptr = (LocalView_p2r9s_b12_00_0032eb5c_ptr4 *) (((u8 *) item_ptr) + 16);
        object_ptr->u32_4 = raw_word;
        object_ptr->u32_8 = bits;
        object_ptr->u32_c = code_word;
        aux_ptr = (void *) (((u8 *) object_ptr) + 16);
      }
      while (((void *) node_ptr) != frame.slot_2f0);
      raw_word = node_ptr->u32_0;
      bits = item_ptr->u32_14;
      code_word = item_ptr->u32_18;
      object_ptr->u8_1c = item_ptr->u8_1c;
      object_ptr->u32_10 = raw_word;
      object_ptr->u32_14 = bits;
      object_ptr->u32_18 = code_word;
    }
    else
    {
      node_ptr = (void *) (&frame.slot_3d0);
      do
      {
        item_ptr = (void *) node_ptr;
        object_ptr = (void *) aux_ptr;
        field_value = item_ptr->u16_2;
        value = item_ptr->u16_4;
        data_word = item_ptr->u16_6;
        object_ptr->u16_0 = item_ptr->u16_0;
        node_ptr = (LocalView_p2r9s_b12_00_0032eb5c_ptr4 *) (((u8 *) item_ptr) + 8);
        object_ptr->u16_2 = field_value;
        object_ptr->u16_4 = value;
        object_ptr->u16_6 = data_word;
        aux_ptr = (void *) (((u8 *) object_ptr) + 8);
      }
      while (((void *) node_ptr) != (&frame.slot_2e8));
      word = item_ptr->u8_c;
      object_ptr->u32_8 = node_ptr->u32_0;
      object_ptr->u8_c = word;
    }
  }
  field_value = 0x48;
  if (object->u16_2 != 0)
  {
    field_value = 0;
  }
  object->u16_2 = field_value;
  return object;
}
