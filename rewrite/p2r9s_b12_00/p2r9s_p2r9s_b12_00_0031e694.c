/* GT PSP EBOOT 0x0031e694 - leaf helper */
#include "p2r9s_b12_00.h"
u32 p2r9s_p2r9s_b12_00_0031e694(Arg0Object_6fcf10 *value)
{
  Frame_0031e694 frame;
  u16 word;
  u16 data_word;
  u16 field_value;
  u32 *aux_ptr;
  void *cursor;
  u32 *temp_ptr;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  LocalView_p2r9s_b12_00_0031e694_ptr3 *object_ptr;
  LocalView_p2r9s_b12_00_0031e694_ptr4 *item_ptr;
  u32 *call_ptr;
  u8 *value_bytes = (u8 *) value;
  FUN_003304e0(((void *) value) + 4);
  if (value->s32_58 == value->s32_4c)
  {
    FUN_00320a60(((void *) value) + 0x40, 1);
    cursor = (void *) GT_LOAD_P(void, value->voidptr_50);
  }
  else
  {
    cursor = (void *) GT_LOAD_P(void, value->voidptr_50);
  }
  aux_ptr = cursor + (value->s32_44 * value->s32_54);
  if (GT_LOAD_P(void, value->voidptr_2c) == 0)
  {
    FUN_0031d5b8(aux_ptr, 0, 0, 0, 0);
  }
  else
  {
    GT_LOAD_FN(Vcall_0031e694_1, GT_LOAD_P(Vtable_0031e694_obj1, ((LocalView_p2r9s_b12_00_0031e694_obj1 *) GT_LOAD_P(void, value->voidptr_2c))->ptr_0)->ptr_8)(frame.slot_110, GT_LOAD_P(void, value->voidptr_2c));
    temp_ptr = &frame.slot_200;
    call_ptr = (void *) frame.slot_110;
    do
    {
      item_ptr = (void *) call_ptr;
      object_ptr = (void *) temp_ptr;
      raw_word = item_ptr->u32_4;
      bits = item_ptr->u32_8;
      code_word = item_ptr->u32_c;
      object_ptr->u32_0 = item_ptr->u32_0;
      call_ptr = ((void *) item_ptr) + 0x10;
      object_ptr->u32_4 = raw_word;
      object_ptr->u32_8 = bits;
      object_ptr->u32_c = code_word;
      temp_ptr = &object_ptr->u32_10;
    }
    while (call_ptr != ((u32 *) (((u8 *) frame.slot_110) + 224)));
    raw_word = item_ptr->u32_14;
    bits = item_ptr->u32_18;
    object_ptr->u32_10 = *call_ptr;
    object_ptr->u32_14 = raw_word;
    object_ptr->u32_18 = bits;
    object_ptr->u8_1c = item_ptr->u8_1c;
    temp_ptr = aux_ptr;
    call_ptr = &frame.slot_200;
    if ((((u32) ((__UINTPTR_TYPE__) aux_ptr)) & 3) == 0)
    {
      do
      {
        item_ptr = (void *) call_ptr;
        object_ptr = (void *) temp_ptr;
        raw_word = item_ptr->u32_4;
        bits = item_ptr->u32_8;
        code_word = item_ptr->u32_c;
        object_ptr->u32_0 = item_ptr->u32_0;
        call_ptr = ((void *) item_ptr) + 0x10;
        object_ptr->u32_4 = raw_word;
        object_ptr->u32_8 = bits;
        object_ptr->u32_c = code_word;
        temp_ptr = &object_ptr->u32_10;
      }
      while (call_ptr != frame.slot_120);
      raw_word = item_ptr->u32_14;
      bits = item_ptr->u32_18;
      object_ptr->u32_10 = *call_ptr;
      object_ptr->u32_14 = raw_word;
      object_ptr->u32_18 = bits;
      object_ptr->u8_1c = item_ptr->u8_1c;
    }
    else
    {
      call_ptr = &frame.slot_200;
      do
      {
        item_ptr = (void *) call_ptr;
        object_ptr = (void *) temp_ptr;
        word = item_ptr->u16_2;
        data_word = item_ptr->u16_4;
        field_value = item_ptr->u16_6;
        object_ptr->u16_0 = item_ptr->u16_0;
        call_ptr = (void *) (((u8 *) item_ptr) + 8);
        object_ptr->u16_2 = word;
        object_ptr->u16_4 = data_word;
        object_ptr->u16_6 = field_value;
        temp_ptr = (void *) (((u8 *) object_ptr) + 8);
      }
      while (call_ptr != frame.slot_118);
      object_ptr->u32_8 = *call_ptr;
      object_ptr->u8_c = item_ptr->u8_c;
    }
  }
  FUN_0031dc74(aux_ptr);
  FUN_00320a8c((Arg0Object_6fcf10 *) (value_bytes + 0x40), 1);
  if (value->s32_64 == 0)
  {
    temp_ptr = (void *) GT_LOAD_P(void, value->voidptr_60);
    if (GT_LOAD_P(void, value->voidptr_60) == gen_arru32_00564b7c)
    {
      temp_ptr = aux_ptr;
    }
    value->u32_68 = 1;
    GT_STORE_P(value->ptr_5c , (void *) temp_ptr);
    GT_STORE_P(value->ptr_60 , (void *) aux_ptr);
  }
  return FUN_0033057c((Arg0Object_6fcf10 *) (value_bytes + 4));
}
