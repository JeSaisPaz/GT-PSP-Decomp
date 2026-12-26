/* GT PSP EBOOT 0x0023ac10 - leaf helper */
#include "p2r9s_b08_00.h"
void p2r9s_p2r9s_b08_00_0023ac10(Arg0Object_4d9e03 *value)
{
  Frame_0023ac10 frame;
  u8 word;
  u16 data_word;
  u16 field_value;
  u16 raw_word;
  u32 bits;
  u32 code_word;
  u32 token;
  u32 *aux_ptr;
  LocalView_p2r9s_b08_00_0023ac10_ptr2 *object_ptr;
  LocalView_p2r9s_b08_00_0023ac10_ptr3 *item_ptr;
  u32 *temp_ptr;
  if (GT_LOAD_P(void, value->voidptr_14) == 0)
  {
    FUN_0031d5b8(((void *) value) + 0x18, 0, 0, 0, 0);
  }
  else
  {
    GT_LOAD_FN(Vcall_0023ac10_1, GT_LOAD_P(Vtable_0023ac10_obj1, ((LocalView_p2r9s_b08_00_0023ac10_obj1 *) GT_LOAD_P(void, value->voidptr_14))->ptr_0)->ptr_8)(frame.slot_100, ((LocalView_p2r9s_b08_00_0023ac10_obj1 *) GT_LOAD_P(void, value->voidptr_14)));
    aux_ptr = &frame.slot_1f0;
    temp_ptr = (void *) frame.slot_100;
    do
    {
      item_ptr = (void *) temp_ptr;
      object_ptr = (void *) aux_ptr;
      bits = item_ptr->u32_4;
      code_word = item_ptr->u32_8;
      token = item_ptr->u32_c;
      object_ptr->u32_0 = item_ptr->u32_0;
      temp_ptr = ((void *) item_ptr) + 0x10;
      object_ptr->u32_4 = bits;
      object_ptr->u32_8 = code_word;
      object_ptr->u32_c = token;
      aux_ptr = &object_ptr->u32_10;
    }
    while (temp_ptr != ((u32 *) (((u8 *) frame.slot_100) + 224)));
    bits = item_ptr->u32_14;
    code_word = item_ptr->u32_18;
    object_ptr->u32_10 = *temp_ptr;
    aux_ptr = ((void *) value) + 0x18;
    object_ptr->u32_14 = bits;
    object_ptr->u32_18 = code_word;
    object_ptr->u8_1c = item_ptr->u8_1c;
    temp_ptr = &frame.slot_1f0;
    if ((((u32) ((__UINTPTR_TYPE__) aux_ptr)) & 3) == 0)
    {
      do
      {
        item_ptr = (void *) temp_ptr;
        object_ptr = (void *) aux_ptr;
        bits = item_ptr->u32_4;
        code_word = item_ptr->u32_8;
        token = item_ptr->u32_c;
        object_ptr->u32_0 = item_ptr->u32_0;
        temp_ptr = ((void *) item_ptr) + 0x10;
        object_ptr->u32_4 = bits;
        object_ptr->u32_8 = code_word;
        object_ptr->u32_c = token;
        aux_ptr = &object_ptr->u32_10;
      }
      while (temp_ptr != frame.slot_110);
      bits = *temp_ptr;
      code_word = item_ptr->u32_14;
      token = item_ptr->u32_18;
      object_ptr->u8_1c = item_ptr->u8_1c;
      object_ptr->u32_10 = bits;
      object_ptr->u32_14 = code_word;
      object_ptr->u32_18 = token;
    }
    else
    {
      temp_ptr = &frame.slot_1f0;
      do
      {
        item_ptr = (void *) temp_ptr;
        object_ptr = (void *) aux_ptr;
        data_word = item_ptr->u16_2;
        field_value = item_ptr->u16_4;
        raw_word = item_ptr->u16_6;
        object_ptr->u16_0 = item_ptr->u16_0;
        temp_ptr = (void *) (((u8 *) item_ptr) + 8);
        object_ptr->u16_2 = data_word;
        object_ptr->u16_4 = field_value;
        object_ptr->u16_6 = raw_word;
        aux_ptr = (void *) (((u8 *) object_ptr) + 8);
      }
      while (temp_ptr != frame.slot_108);
      word = item_ptr->u8_c;
      object_ptr->u32_8 = *temp_ptr;
      object_ptr->u8_c = word;
    }
  }
  return;
}
