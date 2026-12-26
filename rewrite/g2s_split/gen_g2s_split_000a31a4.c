/* GT PSP EBOOT 0x000a31a4 - leaf helper */
#include "g2s_split.h"
s32 gen_g2s_split_000a31a4(u8 *value, u32 *object2)
{
  u32 word;
  u32 data_word;
  u32 field_value;
  LocalView_g2s_split_000a31a4_ptr3 *object_ptr;
  LocalView_g2s_split_000a31a4_ptr3 *item_ptr;
  LocalView_g2s_split_000a31a4_ptr3 *node_ptr;
  u32 *aux_ptr;
  s32 offset;
  u8 *object2_bytes = (u8 *) object2;
  FUN_000a30cc(value);
  object_ptr = (void *) (value + 4);
  aux_ptr = (u32 *) (object2_bytes + 48);
  node_ptr = (void *) object2;
  if (((((u32) ((__UINTPTR_TYPE__) object2)) | ((u32) ((__UINTPTR_TYPE__) object_ptr))) & 3) == 0)
  {
    do
    {
      word = node_ptr->u32_4;
      data_word = node_ptr->u32_8;
      field_value = node_ptr->u32_c;
      object_ptr->u32_0 = node_ptr->u32_0;
      node_ptr = ((void *) node_ptr) + 0x10;
      object_ptr->u32_4 = word;
      object_ptr->u32_8 = data_word;
      object_ptr->u32_c = field_value;
      object_ptr = ((void *) object_ptr) + 0x10;
    }
    while (((void *) node_ptr) != aux_ptr);
  }
  else
  {
    do
    {
      word = node_ptr->u32_4;
      data_word = node_ptr->u32_8;
      field_value = node_ptr->u32_c;
      object_ptr->u32_0 = node_ptr->u32_0;
      node_ptr = ((void *) node_ptr) + 0x10;
      object_ptr->u32_4 = word;
      object_ptr->u32_8 = data_word;
      object_ptr->u32_c = field_value;
      object_ptr = ((void *) object_ptr) + 0x10;
    }
    while (((void *) node_ptr) != aux_ptr);
  }
  node_ptr = (void *) (value + 0x38);
  offset = 0;
  do
  {
    object_ptr = (void *) aux_ptr;
    item_ptr = node_ptr;
    if (((((u32) ((__UINTPTR_TYPE__) aux_ptr)) | ((u32) ((__UINTPTR_TYPE__) node_ptr))) & 3) == 0)
    {
      do
      {
        word = object_ptr->u32_4;
        data_word = object_ptr->u32_8;
        field_value = object_ptr->u32_c;
        item_ptr->u32_0 = object_ptr->u32_0;
        object_ptr = ((void *) object_ptr) + 0x10;
        item_ptr->u32_4 = word;
        item_ptr->u32_8 = data_word;
        item_ptr->u32_c = field_value;
        item_ptr = ((void *) item_ptr) + 0x10;
      }
      while (((void *) object_ptr) != ((u32 *) (object2_bytes + 432)));
    }
    else
    {
      do
      {
        word = object_ptr->u32_4;
        data_word = object_ptr->u32_8;
        field_value = object_ptr->u32_c;
        item_ptr->u32_0 = object_ptr->u32_0;
        object_ptr = (LocalView_g2s_split_000a31a4_ptr3 *) (((u8 *) object_ptr) + 16);
        item_ptr->u32_4 = word;
        item_ptr->u32_8 = data_word;
        item_ptr->u32_c = field_value;
        item_ptr = (LocalView_g2s_split_000a31a4_ptr3 *) (((u8 *) item_ptr) + 16);
      }
      while (((void *) object_ptr) != ((u32 *) (object2_bytes + 432)));
    }
    offset = offset + 1;
    node_ptr = (LocalView_g2s_split_000a31a4_ptr3 *) (((u8 *) node_ptr) + 384);
  }
  while (offset != 3);
  offset = FUN_000a1740();
  return ((s32) ((__INTPTR_TYPE__) object2)) + offset;
}
