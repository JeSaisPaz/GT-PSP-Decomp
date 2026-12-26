/* GT PSP EBOOT 0x0031e894 - leaf helper */
#include "p2r5_b12_00.h"
void p2r5_p2r5_b12_00_0031e894(Arg0Object_071d42 *value)
{
  u32 *aux_ptr;
  u32 *temp_ptr;
  u32 *call_ptr;
  u32 word;
  void *cursor;
  u32 data_word;
  u32 field_value;
  LocalView_p2r5_b12_00_0031e894_ptr4 *object_ptr;
  u32 *data_ptr;
  LocalView_p2r5_b12_00_0031e894_ptr6 *item_ptr;
  LocalView_p2r5_b12_00_0031e894_tmp5 *node_ptr;
  u32 *work_ptr;
  u32 *state_ptr;
  u32 *value_ptr;
  if (value->s32_64 == 0)
  {
    return;
  }
  FUN_003304e0(((void *) value) + 4);
  value_ptr = GT_LOAD_P(void, value->voidptr_4c);
  node_ptr = GT_LOAD_P(void, value->voidptr_64);
  work_ptr = 0;
  if (value_ptr != 0)
  {
    state_ptr = work_ptr;
    call_ptr = 0;
    while (1)
    {
      if (node_ptr->s32_18 == node_ptr->s32_c)
      {
        FUN_00320a60(node_ptr, 1);
        cursor = GT_LOAD_P(void, node_ptr->voidptr_10);
      }
      else
      {
        cursor = GT_LOAD_P(void, node_ptr->voidptr_10);
      }
      work_ptr = cursor + (node_ptr->s32_4 * node_ptr->s32_14);
      aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_50)) + (value->s32_48 * value->s32_54));
      data_ptr = aux_ptr;
      temp_ptr = work_ptr;
      do
      {
        item_ptr = (void *) temp_ptr;
        object_ptr = (void *) data_ptr;
        word = object_ptr->u32_4;
        data_word = object_ptr->u32_8;
        field_value = object_ptr->u32_c;
        item_ptr->u32_0 = object_ptr->u32_0;
        data_ptr = ((void *) object_ptr) + 0x10;
        item_ptr->u32_4 = word;
        item_ptr->u32_8 = data_word;
        item_ptr->u32_c = field_value;
        temp_ptr = &item_ptr->u32_10;
      }
      while (data_ptr != ((u32 *) (((u8 *) aux_ptr) + 240)));
      word = *data_ptr;
      item_ptr->u32_14 = object_ptr->u32_14;
      state_ptr = (u32 *) (((u8 *) state_ptr) + 1);
      item_ptr->u32_10 = word;
      FUN_0031dc74(work_ptr);
      FUN_00320a60(((void *) value) + 0x40, 1);
      FUN_00320a8c(node_ptr, 1);
      if (value_ptr == state_ptr)
        break;
      call_ptr = work_ptr;
    }

    if (call_ptr != 0)
      goto label_1;
  }
  call_ptr = work_ptr;
  if (1 < node_ptr->u32_c)
  {
    call_ptr = FUN_00320ab8(node_ptr, node_ptr->u32_c - 1);
  }
  label_1:
  GT_STORE_P(value->ptr_60 , work_ptr);

  GT_STORE_P(value->ptr_5c , call_ptr);
  FUN_0033057c(((void *) value) + 4);
  return;
}
