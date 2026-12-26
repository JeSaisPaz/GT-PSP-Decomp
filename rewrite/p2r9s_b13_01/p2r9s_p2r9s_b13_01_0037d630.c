/* GT PSP EBOOT 0x0037d630 - leaf helper */
#include "p2r9s_b13_01.h"
Arg2Object_f8b84f *p2r9s_p2r9s_b13_01_0037d630(u32 value, Arg1Object_3cfadc *value2, Arg2Object_f8b84f *value3)
{
  u32 offset;
  u32 word;
  u32 *aux_ptr;
  u32 delta;
  u32 data_word;
  LocalView_p2r9s_b13_01_0037d630_tmp5 *object_ptr;
  u32 *temp_ptr;
  LocalView_p2r9s_b13_01_0037d630_ptr3 *item_ptr;
  u32 *call_ptr;
  u32 state;
  u32 *cursor;
  u32 *data_ptr;
  Arg2Object_f8b84f *node_ptr;
  void *work_ptr;
  u32 *state_ptr;
  void *value_ptr;
  void *scan_ptr;
  void *context_ptr;
  context_ptr = (void *) GT_LOAD_P(void, value3->voidptr_10);
  object_ptr = (void *) value2;
  work_ptr = context_ptr;
  value_ptr = (void *) GT_LOAD_P(void, value2->voidptr_10);
  if (GT_LOAD_P(void, value2->voidptr_10) < context_ptr)
  {
    work_ptr = (void *) GT_LOAD_P(void, value2->voidptr_10);
    object_ptr = (void *) value3;
    value3 = (void *) value2;
    value_ptr = context_ptr;
  }
  scan_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) value_ptr) + (u32) (__UINTPTR_TYPE__) work_ptr));
  node_ptr = (void *) FUN_0037e260(value, object_ptr->s32_4 + ((u32) (GT_LOAD_P(void, object_ptr->voidptr_8) < scan_ptr)));
  aux_ptr = ((void *) node_ptr) + 0x14;
  cursor = (u32 *) (((u8 *) aux_ptr) + (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 4));
  if (aux_ptr < cursor)
  {
    *aux_ptr = 0;
    temp_ptr = aux_ptr;
    while (temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4), temp_ptr < cursor)
    {
      *temp_ptr = 0;
    }

  }
  temp_ptr = ((void *) value3) + 0x14;
  state_ptr = (u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) temp_ptr) + (u32) (__UINTPTR_TYPE__) work_ptr)));
  data_ptr = ((void *) object_ptr) + 0x14;
  if (temp_ptr < state_ptr)
  {
    do
    {
      offset = *temp_ptr;
      state = offset & 0xffff;
      if (state != 0)
      {
        offset = 0;
        item_ptr = (void *) aux_ptr;
        call_ptr = data_ptr;
        do
        {
          delta = item_ptr->u32_0;
          word = *call_ptr;
          call_ptr = (u32 *) (((u8 *) call_ptr) + 4);
          offset = (offset + (delta & 0xffff)) + (state * (word & 0xffff));
          item_ptr->s16_0 = (s16) offset;
          offset = ((offset >> 0x10) + (delta >> 0x10)) + (state * (word >> 0x10));
          item_ptr->s16_2 = (s16) offset;
          offset = offset >> 0x10;
          item_ptr = ((void *) item_ptr) + 4;
        }
        while (((u32) ((__UINTPTR_TYPE__) call_ptr)) < (((u32) ((__UINTPTR_TYPE__) data_ptr)) + ((u32) ((__UINTPTR_TYPE__) value_ptr))));
        item_ptr->u32_0 = offset;
        offset = *temp_ptr;
      }
      offset = offset >> 0x10;
      if (offset != 0)
      {
        word = *aux_ptr;
        delta = 0;
        state = word;
        item_ptr = (void *) aux_ptr;
        call_ptr = data_ptr;
        do
        {
          data_word = *call_ptr;
          item_ptr->s16_0 = (s16) word;
          call_ptr = (u32 *) (((u8 *) call_ptr) + 4);
          delta = (delta + (state >> 0x10)) + (offset * (data_word & 0xffff));
          item_ptr->s16_2 = (s16) delta;
          item_ptr = ((void *) item_ptr) + 4;
          state = item_ptr->u32_0;
          word = ((delta >> 0x10) + (state & 0xffff)) + (offset * (data_word >> 0x10));
          delta = word >> 0x10;
        }
        while (((u32) ((__UINTPTR_TYPE__) call_ptr)) < (((u32) ((__UINTPTR_TYPE__) data_ptr)) + ((u32) ((__UINTPTR_TYPE__) value_ptr))));
        item_ptr->u32_0 = word;
      }
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
    }
    while (temp_ptr < state_ptr);
  }
  if ((scan_ptr != 0) && ((aux_ptr = (u32 *) (((u8 *) cursor) + (-4)), cursor[-1] == 0)))
  {
    object_ptr = 0;
    work_ptr = scan_ptr + (-1);
    while (1)
    {
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + (-4));
      scan_ptr = scan_ptr + (-1);
      if (work_ptr == object_ptr)
        break;
      object_ptr = ((void *) object_ptr) + 1;
      if ((*aux_ptr) != 0)
      {
        GT_STORE_P(node_ptr->ptr_10 , (void *) scan_ptr);
        return node_ptr;
      }
    }

  }
  GT_STORE_P(node_ptr->ptr_10 , (void *) scan_ptr);
  return node_ptr;
}
