/* GT PSP EBOOT 0x000a2c80 - leaf helper */
#include "g2s_split.h"
s32 gen_g2s_split_000a2c80(Arg0Object_3f13fa *value, Arg1Object_21441c *object2)
{
  s32 offset;
  u32 word;
  u32 data_word;
  u32 field_value;
  LocalView_g2s_split_000a2c80_ptr3 *object_ptr;
  LocalView_g2s_split_000a2c80_ptr3 *item_ptr;
  LocalView_g2s_split_000a2c80_ptr3 *node_ptr;
  u8 *object2_bytes = (u8 *) object2;
  item_ptr = ((void *) value) + 4;
  object_ptr = ((void *) object2) + 0x30;
  node_ptr = (void *) object2;
  if (((((u32) ((__UINTPTR_TYPE__) object2)) | ((u32) ((__UINTPTR_TYPE__) item_ptr))) & 3) == 0)
  {
    do
    {
      word = node_ptr->u32_4;
      data_word = node_ptr->u32_8;
      field_value = node_ptr->u32_c;
      item_ptr->u32_0 = node_ptr->u32_0;
      node_ptr = ((void *) node_ptr) + 0x10;
      item_ptr->u32_4 = word;
      item_ptr->u32_8 = data_word;
      item_ptr->u32_c = field_value;
      item_ptr = ((void *) item_ptr) + 0x10;
    }
    while (node_ptr != object_ptr);
  }
  else
  {
    do
    {
      word = node_ptr->u32_4;
      data_word = node_ptr->u32_8;
      field_value = node_ptr->u32_c;
      item_ptr->u32_0 = node_ptr->u32_0;
      node_ptr = ((void *) node_ptr) + 0x10;
      item_ptr->u32_4 = word;
      item_ptr->u32_8 = data_word;
      item_ptr->u32_c = field_value;
      item_ptr = ((void *) item_ptr) + 0x10;
    }
    while (node_ptr != object_ptr);
  }
  node_ptr = (void *) (((u8 *) value) + 0x38);
  if (((((u32) ((__UINTPTR_TYPE__) object_ptr)) | ((u32) ((__UINTPTR_TYPE__) node_ptr))) & 3) == 0)
  {
    do
    {
      word = object_ptr->u32_4;
      data_word = object_ptr->u32_8;
      field_value = object_ptr->u32_c;
      node_ptr->u32_0 = object_ptr->u32_0;
      object_ptr = (LocalView_g2s_split_000a2c80_ptr3 *) (((u8 *) object_ptr) + 16);
      node_ptr->u32_4 = word;
      node_ptr->u32_8 = data_word;
      node_ptr->u32_c = field_value;
      node_ptr = (LocalView_g2s_split_000a2c80_ptr3 *) (((u8 *) node_ptr) + 16);
    }
    while (((void *) object_ptr) != ((Arg1Object_21441c *) (object2_bytes + 1200)));
  }
  else
  {
    do
    {
      word = object_ptr->u32_4;
      data_word = object_ptr->u32_8;
      field_value = object_ptr->u32_c;
      node_ptr->u32_0 = object_ptr->u32_0;
      object_ptr = (LocalView_g2s_split_000a2c80_ptr3 *) (((u8 *) object_ptr) + 16);
      node_ptr->u32_4 = word;
      node_ptr->u32_8 = data_word;
      node_ptr->u32_c = field_value;
      node_ptr = (LocalView_g2s_split_000a2c80_ptr3 *) (((u8 *) node_ptr) + 16);
    }
    while (((void *) object_ptr) != ((Arg1Object_21441c *) (object2_bytes + 1200)));
  }
  word = object2->u32_4b4;
  value->u32_4b8 = object2->u32_4b0;
  value->u32_4bc = word;
  offset = FUN_000a2c70();
  return ((s32) ((__INTPTR_TYPE__) object2)) + offset;
}
