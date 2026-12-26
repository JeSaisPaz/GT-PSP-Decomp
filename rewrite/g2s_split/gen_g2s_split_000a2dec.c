/* GT PSP EBOOT 0x000a2dec - leaf helper */
#include "g2s_split.h"
s32 gen_g2s_split_000a2dec(Arg0Object_0d8643 *value, Arg1Object_21441c *object2)
{
  s32 offset;
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  LocalView_g2s_split_000a2dec_ptr2 *object_ptr;
  LocalView_g2s_split_000a2dec_ptr2 *item_ptr;
  u32 *aux_ptr;
  u8 *value_bytes = (u8 *) value;
  offset = FUN_000a2c70();
  FUN_2d65_00332018(object2, 0, offset);
  item_ptr = ((void *) value) + 4;
  object_ptr = (void *) object2;
  if (((((u32) ((__UINTPTR_TYPE__) item_ptr)) | ((u32) ((__UINTPTR_TYPE__) object2))) & 3) == 0)
  {
    do
    {
      word = item_ptr->u32_4;
      data_word = item_ptr->u32_8;
      field_value = item_ptr->u32_c;
      object_ptr->u32_0 = item_ptr->u32_0;
      item_ptr = ((void *) item_ptr) + 0x10;
      object_ptr->u32_4 = word;
      object_ptr->u32_8 = data_word;
      object_ptr->u32_c = field_value;
      object_ptr = ((void *) object_ptr) + 0x10;
    }
    while (((void *) item_ptr) != (((void *) value) + 0x34));
  }
  else
  {
    do
    {
      word = item_ptr->u32_0;
      data_word = item_ptr->u32_4;
      field_value = item_ptr->u32_8;
      raw_word = item_ptr->u32_c;
      item_ptr = ((void *) item_ptr) + 0x10;
      object_ptr->u32_0 = word;
      object_ptr->u32_4 = data_word;
      object_ptr->u32_8 = field_value;
      object_ptr->u32_c = raw_word;
      object_ptr = (LocalView_g2s_split_000a2dec_ptr2 *) (((u8 *) object_ptr) + 16);
    }
    while (((void *) item_ptr) != (((void *) value) + 0x34));
  }
  object_ptr = (LocalView_g2s_split_000a2dec_ptr2 *) (((u8 *) object2) + 48);
  item_ptr = (void *) (value_bytes + 0x38);
  aux_ptr = (void *) (value_bytes + 0x4b8);
  if (((((u32) ((__UINTPTR_TYPE__) item_ptr)) | ((u32) ((__UINTPTR_TYPE__) object_ptr))) & 3) == 0)
  {
    do
    {
      word = item_ptr->u32_4;
      data_word = item_ptr->u32_8;
      field_value = item_ptr->u32_c;
      object_ptr->u32_0 = item_ptr->u32_0;
      item_ptr = (LocalView_g2s_split_000a2dec_ptr2 *) (((u8 *) item_ptr) + 16);
      object_ptr->u32_4 = word;
      object_ptr->u32_8 = data_word;
      object_ptr->u32_c = field_value;
      object_ptr = (LocalView_g2s_split_000a2dec_ptr2 *) (((u8 *) object_ptr) + 16);
    }
    while (((void *) item_ptr) != aux_ptr);
  }
  else
  {
    do
    {
      word = item_ptr->u32_0;
      data_word = item_ptr->u32_4;
      field_value = item_ptr->u32_8;
      raw_word = item_ptr->u32_c;
      item_ptr = (LocalView_g2s_split_000a2dec_ptr2 *) (((u8 *) item_ptr) + 16);
      object_ptr->u32_0 = word;
      object_ptr->u32_4 = data_word;
      object_ptr->u32_8 = field_value;
      object_ptr->u32_c = raw_word;
      object_ptr = (LocalView_g2s_split_000a2dec_ptr2 *) (((u8 *) object_ptr) + 16);
    }
    while (((void *) item_ptr) != aux_ptr);
  }
  word = value->u32_4bc;
  object2->u32_4b0 = *aux_ptr;
  object2->u32_4b4 = word;
  return ((s32) ((__INTPTR_TYPE__) object2)) + offset;
}
