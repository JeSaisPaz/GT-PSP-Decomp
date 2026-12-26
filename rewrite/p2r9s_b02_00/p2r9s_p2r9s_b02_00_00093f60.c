/* GT PSP EBOOT 0x00093f60 - leaf helper */
#include "p2r9s_b02_00.h"
u32 *p2r9s_p2r9s_b02_00_00093f60(Arg0Object_bd1476 *object, Arg1Object_cdd6a1 *object2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7)
{
  u32 offset;
  s32 word;
  u32 delta;
  u32 value;
  u32 *aux_ptr;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 *temp_ptr;
  LocalView_p2r9s_b02_00_00093f60_ptr3 *object_ptr;
  LocalView_p2r9s_b02_00_00093f60_ptr4 *item_ptr;
  u8 *object2_bytes = (u8 *) object2;
  (void) value3;
  (void) value4;
  (void) value5;
  (void) value6;
  FUN_00092ee0(object);
  object = (void *) GT_LOAD_P(Arg0Object_bd1476, object->ptr_0);
  temp_ptr = (void *) object2;
  aux_ptr = (void *) object;
  if (((((u32) ((__UINTPTR_TYPE__) object2)) | ((u32) ((__UINTPTR_TYPE__) object))) & 3) == 0)
  {
    do
    {
      item_ptr = (void *) aux_ptr;
      object_ptr = (void *) temp_ptr;
      data_word = object_ptr->u32_4;
      field_value = object_ptr->u32_8;
      raw_word = object_ptr->u32_c;
      item_ptr->u32_0 = object_ptr->u32_0;
      temp_ptr = ((void *) object_ptr) + 0x10;
      item_ptr->u32_4 = data_word;
      item_ptr->u32_8 = field_value;
      item_ptr->u32_c = raw_word;
      aux_ptr = &item_ptr->u32_10;
    }
    while (temp_ptr != (((void *) object2) + 0x80));
    data_word = *temp_ptr;
    field_value = object_ptr->u32_14;
    item_ptr->u32_18 = object_ptr->u32_18;
    item_ptr->u32_10 = data_word;
    item_ptr->u32_14 = field_value;
  }
  else
  {
    do
    {
      item_ptr = (void *) aux_ptr;
      object_ptr = (void *) temp_ptr;
      data_word = object_ptr->u32_4;
      field_value = object_ptr->u32_8;
      raw_word = object_ptr->u32_c;
      item_ptr->u32_0 = object_ptr->u32_0;
      temp_ptr = ((void *) object_ptr) + 0x10;
      item_ptr->u32_4 = data_word;
      item_ptr->u32_8 = field_value;
      item_ptr->u32_c = raw_word;
      aux_ptr = &item_ptr->u32_10;
    }
    while (temp_ptr != (((void *) object2) + 0x80));
    field_value = object_ptr->u32_14;
    data_word = object_ptr->u32_18;
    item_ptr->u32_10 = *temp_ptr;
    item_ptr->u32_18 = data_word;
    item_ptr->u32_14 = field_value;
  }
  offset = (((s32) ((__INTPTR_TYPE__) object2)) + 0x97U) & 3;
  word = *((s32 *) ((object2_bytes + 0x97U) - offset));
  data_word = object2->u32_90;
  field_value = object2->u32_98;
  delta = ((u32) ((__UINTPTR_TYPE__) ((Arg1Object_cdd6a1 *) (object2_bytes + 148)))) & 3;
  value = *((u32 *) ((object2_bytes + 148) - delta));
  object->u32_8c = object2->u32_8c;
  object->u32_90 = data_word;
  object->u32_94 = (((word << ((3 - offset) * 8)) | (value7 & (((u32) (0xffffffffull >> ((offset + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - delta) * 8))))) | (value >> (delta * 8));
  object->u32_98 = field_value;
  object->u32_9c = object2->u32_9c;
  field_value = object2->u32_a4;
  data_word = object2->u32_ac;
  raw_word = object2->u32_a8;
  object->u32_a0 = object2->u32_a0;
  object->u32_ac = data_word;
  object->u32_a4 = field_value;
  object->u32_a8 = raw_word;
  data_word = object2->u32_b4;
  object->u32_b0 = object2->u32_b0;
  object->u32_b4 = data_word;
  return (void *) (object2_bytes + 192);
}
