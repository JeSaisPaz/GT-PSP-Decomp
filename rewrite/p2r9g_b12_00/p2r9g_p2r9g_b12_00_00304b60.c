/* GT PSP EBOOT 0x00304b60 - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_00304b60(Arg1Object_30381c *object, Arg1Object_30381c *object2)
{
  u8 word;
  u8 value;
  u8 data_word;
  u8 field_value;
  u8 raw_word;
  u16 bits;
  u16 code_word;
  u32 token;
  u32 payload;
  u32 raw_value;
  LocalView_p2r9g_b12_00_00304b60_ptr2 *object_ptr;
  LocalView_p2r9g_b12_00_00304b60_ptr2 *item_ptr;
  LocalView_p2r9g_b12_00_00304b60_ptr2 *node_ptr;
  u32 cell;
  u8 *object2_bytes = (u8 *) object2;
  token = object2->u32_0;
  raw_value = object2->u32_4;
  field_value = object2->u8_9;
  raw_word = object2->u8_a;
  cell = object2->u32_c;
  word = object2->u8_38;
  value = object2->u8_39;
  data_word = object2->u8_3a;
  code_word = object2->u16_1a4;
  bits = object2->u16_3c;
  object->u8_8 = object2->u8_8;
  object->u32_0 = token;
  object->u32_4 = raw_value;
  object->u8_9 = field_value;
  object->u8_a = raw_word;
  object->u32_c = cell;
  object->u8_38 = word;
  object->u8_39 = value;
  object->u8_3a = data_word;
  object->u16_1a4 = code_word;
  object->u16_3c = bits;
  FUN_00305298(((void *) object) + 0x10, ((void *) object2) + 0x10);
  item_ptr = ((void *) object2) + 0x44;
  object_ptr = ((void *) object) + 0x44;
  object->u32_40 = object2->u32_40;
  node_ptr = ((void *) object2) + 0xe4;
  if (((((u32) ((__UINTPTR_TYPE__) item_ptr)) | ((u32) ((__UINTPTR_TYPE__) object_ptr))) & 3) == 0)
  {
    do
    {
      token = item_ptr->u32_4;
      raw_value = item_ptr->u32_8;
      cell = item_ptr->u32_c;
      object_ptr->u32_0 = item_ptr->u32_0;
      item_ptr = ((void *) item_ptr) + 0x10;
      object_ptr->u32_4 = token;
      object_ptr->u32_8 = raw_value;
      object_ptr->u32_c = cell;
      object_ptr = (LocalView_p2r9g_b12_00_00304b60_ptr2 *) (((u8 *) object_ptr) + 16);
    }
    while (item_ptr != node_ptr);
  }
  else
  {
    do
    {
      token = item_ptr->u32_0;
      raw_value = item_ptr->u32_4;
      cell = item_ptr->u32_8;
      payload = item_ptr->u32_c;
      item_ptr = (LocalView_p2r9g_b12_00_00304b60_ptr2 *) (((u8 *) item_ptr) + 16);
      object_ptr->u32_0 = token;
      object_ptr->u32_4 = raw_value;
      object_ptr->u32_8 = cell;
      object_ptr->u32_c = payload;
      object_ptr = (LocalView_p2r9g_b12_00_00304b60_ptr2 *) (((u8 *) object_ptr) + 16);
    }
    while (item_ptr != node_ptr);
  }
  object_ptr = (LocalView_p2r9g_b12_00_00304b60_ptr2 *) (((u8 *) object) + 228);
  if (((((u32) ((__UINTPTR_TYPE__) node_ptr)) | ((u32) ((__UINTPTR_TYPE__) object_ptr))) & 3) == 0)
  {
    do
    {
      token = node_ptr->u32_4;
      raw_value = node_ptr->u32_8;
      cell = node_ptr->u32_c;
      object_ptr->u32_0 = node_ptr->u32_0;
      node_ptr = (LocalView_p2r9g_b12_00_00304b60_ptr2 *) (((u8 *) node_ptr) + 16);
      object_ptr->u32_4 = token;
      object_ptr->u32_8 = raw_value;
      object_ptr->u32_c = cell;
      object_ptr = (LocalView_p2r9g_b12_00_00304b60_ptr2 *) (((u8 *) object_ptr) + 16);
    }
    while (((void *) node_ptr) != ((Arg1Object_30381c *) (object2_bytes + 420)));
  }
  else
  {
    do
    {
      token = node_ptr->u32_0;
      raw_value = node_ptr->u32_4;
      cell = node_ptr->u32_8;
      payload = node_ptr->u32_c;
      node_ptr = (LocalView_p2r9g_b12_00_00304b60_ptr2 *) (((u8 *) node_ptr) + 16);
      object_ptr->u32_0 = token;
      object_ptr->u32_4 = raw_value;
      object_ptr->u32_8 = cell;
      object_ptr->u32_c = payload;
      object_ptr = (LocalView_p2r9g_b12_00_00304b60_ptr2 *) (((u8 *) object_ptr) + 16);
    }
    while (((void *) node_ptr) != ((Arg1Object_30381c *) (object2_bytes + 420)));
  }
  object->u32_1a8 = object2->u32_1a8;
  return;
}
