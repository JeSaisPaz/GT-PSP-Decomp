/* GT PSP EBOOT 0x000fa08c - leaf helper */
#include "p2_b03_00.h"
s32 gen_p2_b03_00_000fa08c(Arg0Object_c58012 *object, u32 value2, s32 value3, u32 value4)
{
  Frame_000fa08c frame;
  s32 word;
  u32 value;
  s32 data_word;
  u32 field_value;
  s32 raw_word;
  u32 bits;
  s32 *aux_ptr;
  LocalView_p2_b03_00_000fa08c_ptr2 *object_ptr;
  LocalView_p2_b03_00_000fa08c_ptr2 *item_ptr;
  LocalView_p2_b03_00_000fa08c_ptr4 *node_ptr;
  s32 *temp_ptr;
  LocalView_p2_b03_00_000fa08c_ptr6 *record_ptr;
  u32 *call_ptr;
  FUN_00308e58(frame.slot_e0);
  FUN_000f9f98(object);
  if (value3 == 0)
  {
    FUN_0030c204(frame.slot_60, value2, 1);
    aux_ptr = frame.slot_160;
    call_ptr = frame.slot_60;
    do
    {
      record_ptr = (void *) call_ptr;
      node_ptr = (void *) aux_ptr;
      value = record_ptr->u32_4;
      field_value = record_ptr->u32_8;
      bits = record_ptr->u32_c;
      node_ptr->u32_0 = record_ptr->u32_0;
      call_ptr = ((void *) record_ptr) + 0x10;
      node_ptr->u32_4 = value;
      node_ptr->u32_8 = field_value;
      node_ptr->u32_c = bits;
      aux_ptr = (void *) (&node_ptr->u32_10);
    }
    while (call_ptr != ((u32 *) (((u8 *) frame.slot_60) + 48)));
    value = *call_ptr;
    field_value = record_ptr->u32_14;
    node_ptr->u32_18 = record_ptr->u32_18;
    node_ptr->u32_10 = value;
    node_ptr->u32_14 = field_value;
    aux_ptr = frame.slot_160;
    temp_ptr = frame.slot_e0;
    do
    {
      item_ptr = (void *) temp_ptr;
      object_ptr = (void *) aux_ptr;
      word = object_ptr->s32_4;
      data_word = object_ptr->s32_8;
      raw_word = object_ptr->s32_c;
      item_ptr->s32_0 = object_ptr->s32_0;
      aux_ptr = &object_ptr->s32_10;
      item_ptr->s32_4 = word;
      item_ptr->s32_8 = data_word;
      item_ptr->s32_c = raw_word;
      temp_ptr = &item_ptr->s32_10;
    }
    while (aux_ptr != ((s32 *) (((u8 *) frame.slot_160) + 48)));
    word = *aux_ptr;
    data_word = object_ptr->s32_14;
    item_ptr->s32_18 = object_ptr->s32_18;
    item_ptr->s32_10 = word;
    item_ptr->s32_14 = data_word;
    object->s32_4 = frame.slot_e0[8];
  }
  else
  {
    FUN_0030c170(frame.slot_a0, value2, value3, value4, 1);
    aux_ptr = frame.slot_120;
    temp_ptr = frame.slot_a0;
    do
    {
      item_ptr = (void *) temp_ptr;
      object_ptr = (void *) aux_ptr;
      word = item_ptr->s32_4;
      data_word = item_ptr->s32_8;
      raw_word = item_ptr->s32_c;
      object_ptr->s32_0 = item_ptr->s32_0;
      temp_ptr = &item_ptr->s32_10;
      object_ptr->s32_4 = word;
      object_ptr->s32_8 = data_word;
      object_ptr->s32_c = raw_word;
      aux_ptr = &object_ptr->s32_10;
    }
    while (temp_ptr != ((s32 *) (((u8 *) frame.slot_a0) + 48)));
    word = *temp_ptr;
    data_word = item_ptr->s32_14;
    object_ptr->s32_18 = item_ptr->s32_18;
    object_ptr->s32_10 = word;
    object_ptr->s32_14 = data_word;
    aux_ptr = frame.slot_120;
    temp_ptr = frame.slot_e0;
    do
    {
      item_ptr = (void *) temp_ptr;
      object_ptr = (void *) aux_ptr;
      word = object_ptr->s32_4;
      data_word = object_ptr->s32_8;
      raw_word = object_ptr->s32_c;
      item_ptr->s32_0 = object_ptr->s32_0;
      aux_ptr = (void *) (((u8 *) object_ptr) + 16);
      item_ptr->s32_4 = word;
      item_ptr->s32_8 = data_word;
      item_ptr->s32_c = raw_word;
      temp_ptr = (void *) (((u8 *) item_ptr) + 16);
    }
    while (aux_ptr != ((s32 *) (((u8 *) frame.slot_120) + 48)));
    word = *aux_ptr;
    data_word = object_ptr->s32_14;
    item_ptr->s32_18 = object_ptr->s32_18;
    item_ptr->s32_10 = word;
    item_ptr->s32_14 = data_word;
  }
  if ((frame.slot_e0[4] == 0) && (frame.slot_e0[5] == 0))
  {
    object->s32_0 = 0;
  }
  else
  {
    object->s32_0 = frame.slot_e0[8];
  }
  word = 0;
  if (object->s32_0 != 0)
  {
    FUN_000f9fe0(GT_LOAD_P(void, object->voidptr_0));
    word = object->s32_0;
  }
  return word;
}
