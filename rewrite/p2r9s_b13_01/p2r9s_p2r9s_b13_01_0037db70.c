/* GT PSP EBOOT 0x0037db70 - leaf helper */
#include "p2r9s_b13_01.h"
LocalView_p2r9s_b13_01_0037db70_tmp *p2r9s_p2r9s_b13_01_0037db70(u32 value, void *value2, Arg2Object_339e38 *value3)
{
  LocalView_p2r9s_b13_01_0037db70_tmp *object_ptr;
  LocalView_p2r9s_b13_01_0037db70_tmp2 *item_ptr;
  s32 word;
  s32 *cursor;
  u32 data_word;
  LocalView_p2r9s_b13_01_0037db70_tmp5 *node_ptr;
  u32 *aux_ptr;
  LocalView_p2r9s_b13_01_0037db70_ptr3 *record_ptr;
  u32 *temp_ptr;
  void *call_ptr;
  u32 *data_ptr;
  u32 *work_ptr;
  u8 *state_ptr;
  void *value_ptr;
  value_ptr = (void *) FUN_0037db0c(value2, value3);
  if (value_ptr == 0)
  {
    object_ptr = (void *) FUN_0037e260(value, 0);
    object_ptr->u32_10 = 1;
    object_ptr->u32_14 = 0;
    return object_ptr;
  }
  node_ptr = value2;
  if (((s32) gt_u32_from_ptr(value_ptr)) < 0)
  {
    node_ptr = (void *) value3;
    value3 = value2;
  }
  item_ptr = (void *) FUN_0037e260(value, node_ptr->u32_4);
  call_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_10);
  word = value3->s32_10;
  temp_ptr = ((void *) node_ptr) + 0x14;
  aux_ptr = ((void *) value3) + 0x14;
  item_ptr->u32_c = (u32) (((s32) gt_u32_from_ptr(value_ptr)) < 0);
  work_ptr = (u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) temp_ptr) + (u32) (__UINTPTR_TYPE__) call_ptr)));
  data_ptr = (u32 *) (((u8 *) aux_ptr) + (word * 4));
  object_ptr = 0;
  cursor = ((void *) item_ptr) + 0x14;
  do
  {
    record_ptr = (void *) cursor;
    data_word = *aux_ptr;
    aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
    node_ptr = ((void *) object_ptr) + ((s32) (((*temp_ptr) & 0xffff) - (data_word & 0xffff)));
    value_ptr = (void *) ((__INTPTR_TYPE__) ((((*temp_ptr) >> 0x10) - (data_word >> 0x10)) + (((s32) ((__INTPTR_TYPE__) node_ptr)) >> 0x10)));
    record_ptr->s16_2 = (s16) ((__INTPTR_TYPE__) value_ptr);
    temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
    value_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) value_ptr)) >> 0x10));
    record_ptr->s16_0 = (s16) ((__INTPTR_TYPE__) node_ptr);
    cursor = ((void *) record_ptr) + 4;
  }
  while (aux_ptr < data_ptr);
  if (temp_ptr < work_ptr)
  {
    do
    {
      record_ptr = (void *) cursor;
      data_word = *temp_ptr;
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
      node_ptr = value_ptr + (data_word & 0xffff);
      value_ptr = (void *) ((__INTPTR_TYPE__) ((data_word >> 0x10) + (((s32) ((__INTPTR_TYPE__) node_ptr)) >> 0x10)));
      record_ptr->s16_2 = (s16) ((__INTPTR_TYPE__) value_ptr);
      value_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) value_ptr)) >> 0x10));
      record_ptr->s16_0 = (s16) ((__INTPTR_TYPE__) node_ptr);
      cursor = (void *) (((u8 *) record_ptr) + 4);
    }
    while (temp_ptr < work_ptr);
    object_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
  }
  cursor = (s32 *) (((u8 *) cursor) + (-4));
  node_ptr = call_ptr;
  if (object_ptr == 0)
  {
    do
    {
      node_ptr = (LocalView_p2r9s_b13_01_0037db70_tmp5 *) (((u8 *) call_ptr) + (-1));
      if (cursor[-1] != 0)
        goto label_1;
      cursor = (s32 *) (((u8 *) cursor) + (-8));
      call_ptr = ((u8 *) call_ptr) + (-2);
    }
    while ((*cursor) == 0);
    GT_STORE_P(item_ptr->ptr_10 , (void *) call_ptr);
  }
  else
  {
    label_1:
    GT_STORE_P(item_ptr->ptr_10 , (void *) node_ptr);

  }
  return (void *) item_ptr;
}
