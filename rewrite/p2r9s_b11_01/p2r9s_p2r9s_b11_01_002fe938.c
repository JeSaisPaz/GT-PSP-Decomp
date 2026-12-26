/* GT PSP EBOOT 0x002fe938 - leaf helper */
#include "p2r9s_b11_01.h"
#include "../include/gt_fpu.h"
LocalView_p2r9s_b11_01_002fe938_ptr6 *p2r9s_p2r9s_b11_01_002fe938(Arg0Object_eed0dc *object, Arg1Object_6aa3d4 *object2)
{
  Frame_002fe938 frame;
  u16 word;
  u16 value;
  u16 data_word;
  u16 field_value;
  u16 raw_word;
  s16 bits;
  u8 *cursor;
  u32 code_word;
  u32 token;
  u32 payload;
  s16 *aux_ptr;
  u32 raw_value;
  LocalView_p2r9s_b11_01_002fe938_ptr2 *object_ptr;
  u32 cell;
  LocalView_p2r9s_b11_01_002fe938_ptr2 *item_ptr;
  u32 slot_value;
  u32 entry_value;
  LocalView_p2r9s_b11_01_002fe938_ptr4 *node_ptr;
  u32 quantity;
  u32 number;
  u32 number_1;
  float value_f;
  u32 number_2;
  u32 number_3;
  u32 number_4;
  u32 number_5;
  u32 number_6;
  u32 *temp_ptr;
  LocalView_p2r9s_b11_01_002fe938_ptr6 *record_ptr;
  u8 *object2_bytes = (u8 *) object2;
  u8 *object_bytes = (u8 *) object;
  cursor = (u8 *) ((__INTPTR_TYPE__) ((s32) ((s16) object->s32_c)));
  if (cursor == ((void *) ((__INTPTR_TYPE__) (-1))))
  {
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b11_01_002fe938_ptr6, object->ptr_4);
    if (record_ptr == GT_LOAD_P(void, object->voidptr_8))
    {
      fn_str_vector_m_insert_aux_00444488(object, record_ptr, object2);
      cursor = (void *) GT_LOAD_P(LocalView_p2r9s_b11_01_002fe938_ptr6, object->ptr_4);
    }
    else
    {
      object_ptr = ((void *) object2) + 0x5c;
      cursor = 0;
      if (record_ptr != 0)
      {
        code_word = object2->u32_4;
        token = object2->u32_8;
        raw_value = object2->u32_10;
        payload = object2->u32_c;
        cell = object2->u32_14;
        slot_value = object2->u32_18;
        entry_value = object2->u32_1c;
        quantity = object2->u32_20;
        number = object2->u32_24;
        number_1 = object2->u32_28;
        value_f = GenBitsF32((u32) object2->u32_2c);
        number_2 = object2->u32_30;
        number_3 = object2->u32_34;
        number_4 = object2->u32_38;
        number_5 = object2->u32_3c;
        number_6 = object2->u32_40;
        record_ptr->u32_0 = object2->u32_0;
        record_ptr->u32_4 = code_word;
        record_ptr->u32_8 = token;
        record_ptr->u32_c = payload;
        record_ptr->u32_10 = raw_value;
        record_ptr->u32_14 = cell;
        record_ptr->u32_18 = slot_value;
        record_ptr->u32_1c = entry_value;
        record_ptr->u32_20 = quantity;
        record_ptr->u32_24 = number;
        record_ptr->u32_28 = number_1;
        record_ptr->u32_2c = gt_fpu_bits(value_f);
        record_ptr->u32_30 = number_2;
        record_ptr->u32_34 = number_3;
        record_ptr->u32_38 = number_4;
        record_ptr->u32_3c = number_5;
        record_ptr->u32_40 = number_6;
        code_word = object2->u32_48;
        token = object2->u32_4c;
        payload = object2->u32_50;
        raw_value = object2->u32_54;
        cell = object2->u32_58;
        record_ptr->u32_44 = object2->u32_44;
        record_ptr->u32_48 = code_word;
        record_ptr->u32_4c = token;
        record_ptr->u32_50 = payload;
        record_ptr->u32_54 = raw_value;
        record_ptr->u32_58 = cell;
        item_ptr = ((void *) record_ptr) + 0x5c;
        do
        {
          code_word = object_ptr->u32_4;
          token = object_ptr->u32_8;
          payload = object_ptr->u32_c;
          item_ptr->u32_0 = object_ptr->u32_0;
          object_ptr = ((void *) object_ptr) + 0x10;
          temp_ptr = ((void *) item_ptr) + 0x10;
          item_ptr->u32_4 = code_word;
          item_ptr->u32_8 = token;
          item_ptr->u32_c = payload;
          item_ptr = (void *) temp_ptr;
        }
        while (object_ptr != (((void *) object2) + 0x7c));
        node_ptr = ((void *) record_ptr) + 0x98;
        item_ptr = (LocalView_p2r9s_b11_01_002fe938_ptr2 *) (object2_bytes + 152);
        *temp_ptr = object_ptr->u32_0;
        cursor = (u8 *) ((__INTPTR_TYPE__) 1);
        code_word = object2->u32_84;
        token = object2->u32_88;
        payload = object2->u32_8c;
        raw_value = object2->u32_90;
        cell = object2->u32_94;
        record_ptr->u32_80 = object2->u32_80;
        record_ptr->u32_84 = code_word;
        record_ptr->u32_88 = token;
        record_ptr->u32_8c = payload;
        record_ptr->u32_90 = raw_value;
        record_ptr->u32_94 = cell;
        do
        {
          code_word = item_ptr->u32_4;
          token = item_ptr->u32_8;
          cursor = cursor + (-1);
          node_ptr->u32_0 = item_ptr->u32_0;
          item_ptr = (LocalView_p2r9s_b11_01_002fe938_ptr2 *) (((u8 *) item_ptr) + 12);
          node_ptr->u32_4 = code_word;
          node_ptr->u32_8 = token;
          node_ptr = (LocalView_p2r9s_b11_01_002fe938_ptr4 *) (((u8 *) node_ptr) + 12);
        }
        while (cursor != ((void *) ((__INTPTR_TYPE__) (-1))));
        code_word = object2->u32_b4;
        token = object2->u32_b8;
        payload = object2->u32_bc;
        raw_value = object2->u32_c0;
        cell = object2->u32_c4;
        slot_value = object2->u32_c8;
        entry_value = object2->u32_cc;
        quantity = object2->u32_d0;
        value_f = object2->f32_d4;
        number = object2->u32_d8;
        number_1 = object2->u32_dc;
        word = object2->u16_e0;
        value = object2->u16_e2;
        data_word = object2->u16_e4;
        field_value = object2->u16_e6;
        raw_word = object2->u16_e8;
        record_ptr->u32_b0 = object2->u32_b0;
        record_ptr->u32_b4 = code_word;
        record_ptr->u32_b8 = token;
        record_ptr->u32_bc = payload;
        record_ptr->u32_c0 = raw_value;
        record_ptr->u32_c4 = cell;
        record_ptr->u32_c8 = slot_value;
        record_ptr->u32_cc = entry_value;
        record_ptr->u32_d0 = quantity;
        record_ptr->f32_d4 = value_f;
        record_ptr->u32_d8 = number;
        record_ptr->u32_dc = number_1;
        record_ptr->u16_e0 = word;
        record_ptr->u16_e2 = value;
        record_ptr->u16_e4 = data_word;
        record_ptr->u16_e6 = field_value;
        record_ptr->u16_e8 = raw_word;
        word = object2->u16_ec;
        value = object2->u16_ee;
        record_ptr->u16_ea = object2->u16_ea;
        record_ptr->u16_ee = value;
        record_ptr->u16_ec = word;
        cursor = (void *) GT_LOAD_P(LocalView_p2r9s_b11_01_002fe938_ptr6, object->ptr_4);
      }
      cursor = cursor + 0xf0;
      GT_STORE_P(object->ptr_4 , (void *) cursor);
    }
    record_ptr = (void *) (cursor + (-0xf0));
    if (record_ptr == 0)
    {
      return 0;
    }
    cursor = (void *) GT_LOAD_P(void, object->voidptr_0);
  }
  else
  {
    record_ptr = 0;
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) cursor)))
    {
      record_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b11_01_002fe938_ptr6, object->ptr_14)->voidptr_0) + (((s32) ((__INTPTR_TYPE__) cursor)) * 0xf0);
    }
    GT_STORE_P(frame.slot_88 , (void *) GT_LOAD_P(LocalView_p2r9s_b11_01_002fe938_ptr6, object->ptr_14));
    frame.slot_40 = 0;
    GT_STORE_P(frame.slot_74 , 0);
    frame.slot_80 = 0;
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) cursor)))
    {
      GT_STORE_P(frame.slot_74 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b11_01_002fe938_ptr6, frame.slot_88)->voidptr_0)) + (u32) (((s32) ((__INTPTR_TYPE__) cursor)) * 0xf0)));
    }
    frame.slot_50 = 0;
    frame.slot_70 = 0;
    GT_STORE_P(frame.slot_84 , (void *) record_ptr);
    GT_STORE_P(frame.slot_78 , (void *) GT_LOAD_P(LocalView_p2r9s_b11_01_002fe938_ptr6, frame.slot_88));
    GT_STORE_P(frame.slot_58 , (void *) GT_LOAD_P(LocalView_p2r9s_b11_01_002fe938_ptr6, frame.slot_88));
    GT_STORE_P(frame.slot_54 , (void *) GT_LOAD_P(LocalView_p2r9s_b11_01_002fe938_ptr6, frame.slot_74));
    GT_STORE_P(frame.slot_48 , (void *) GT_LOAD_P(LocalView_p2r9s_b11_01_002fe938_ptr6, frame.slot_88));
    GT_STORE_P(frame.slot_44 , (void *) record_ptr);
    FUN_00444120(&frame.slot_30, (Arg0Object_eed0dc *) (object_bytes + 12), frame.slot_7c);
    frame.slot_6c = frame.slot_30;
    frame.slot_64 = frame.slot_28;
    frame.slot_68 = frame.slot_2c;
    frame.slot_60 = frame.slot_24;
    object_ptr = (void *) object2;
    item_ptr = (void *) record_ptr;
    do
    {
      code_word = object_ptr->u32_4;
      token = object_ptr->u32_8;
      payload = object_ptr->u32_c;
      item_ptr->u32_0 = object_ptr->u32_0;
      object_ptr = (LocalView_p2r9s_b11_01_002fe938_ptr2 *) (((u8 *) object_ptr) + 16);
      item_ptr->u32_4 = code_word;
      item_ptr->u32_8 = token;
      item_ptr->u32_c = payload;
      item_ptr = (LocalView_p2r9s_b11_01_002fe938_ptr2 *) (((u8 *) item_ptr) + 16);
    }
    while (((void *) object_ptr) != ((Arg1Object_6aa3d4 *) (object2_bytes + 240)));
    cursor = (void *) GT_LOAD_P(void, object->voidptr_0);
  }
  frame.slot_90[0] = ((s16) ((((u8 *) record_ptr) - cursor) >> 4)) * (-0x1111);
  bits = -1;
  record_ptr->s16_e8 = (s16) object->s32_1c;
  if (record_ptr != 0)
  {
    bits = ((s16) ((((s32) ((__INTPTR_TYPE__) record_ptr)) - GT_LOAD_P(LocalView_p2r9s_b11_01_NestedView_002fe938_1, object->ptr_24)->s32_0) >> 4)) * (-0x1111);
  }
  if (((s16) object->s32_1c) == (-1))
  {
    object->s16_1e = bits;
  }
  object->s16_1c = bits;
  object->s32_20 = object->s32_20 + 1;
  if ((object2->u16_e2 & 0x80) == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_30);
    if (aux_ptr == GT_LOAD_P(void, object->voidptr_34))
    {
      fn_str_vector_m_insert_aux_00443ea4((Arg0Object_eed0dc *) (object_bytes + 44), aux_ptr, frame.slot_90);
    }
    else
    {
      if (aux_ptr == 0)
      {
        cursor = 0;
      }
      else
      {
        *aux_ptr = frame.slot_90[0];
        cursor = (void *) GT_LOAD_P(void, object->voidptr_30);
      }
      GT_STORE_P(object->ptr_30 , (void *) (cursor + 2));
    }
  }
  return record_ptr;
}
