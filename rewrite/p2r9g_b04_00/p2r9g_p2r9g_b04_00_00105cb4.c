/* GT PSP EBOOT 0x00105cb4 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_00105cb4(Arg0Object_9d6099 *value)
{
  u16 word;
  s32 *aux_ptr;
  s32 offset;
  LocalView_p2r9g_b04_00_00105cb4_ptr2 *object_ptr;
  void *cursor;
  u32 data_word;
  u32 field_value;
  s32 delta;
  u8 *scan_ptr;
  void *temp_ptr;
  field_value = (u32) value->u16_10;
  data_word = (u32) value->u16_12;
  offset = value->s32_4;
  GT_STORE_P(value->ptr_4 , (void *) ((void *) value));
  scan_ptr = ((u8 *) value) - offset;
  cursor = scan_ptr + value->s32_14;
  delta = 0;
  GT_STORE_P(value->ptr_14 , (void *) cursor);
  if (((s32) (field_value * data_word)) < 1)
  {
    cursor = (void *) GT_LOAD_P(void, value->voidptr_34);
  }
  else
  {
    while (1)
    {
      object_ptr = cursor + (delta * 4);
      cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
      aux_ptr = (s32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) scan_ptr + (u32) (__UINTPTR_TYPE__) cursor)));
      if (cursor != 0)
      {
        GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) aux_ptr));
        cursor = (void *) ((__INTPTR_TYPE__) (*aux_ptr));
        if (cursor == 0)
        {
          word = value->u16_10;
        }
        else
        {
          do
          {
            *aux_ptr = ((u32) ((__UINTPTR_TYPE__) scan_ptr)) + ((u32) ((__UINTPTR_TYPE__) cursor));
            aux_ptr = (s32 *) (((u8 *) aux_ptr) + 4);
            cursor = (void *) ((__INTPTR_TYPE__) (*aux_ptr));
          }
          while (cursor != 0);
          word = value->u16_10;
        }
        field_value = (u32) word;
        data_word = (u32) value->u16_12;
      }
      delta = delta + 1;
      if (((s32) (data_word * field_value)) <= delta)
        break;
      cursor = (void *) GT_LOAD_P(void, value->voidptr_14);
    }

    cursor = (void *) GT_LOAD_P(void, value->voidptr_34);
  }
  temp_ptr = (void *) GT_LOAD_P(void, value->voidptr_30);
  aux_ptr = (s32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) scan_ptr + (u32) (__UINTPTR_TYPE__) cursor)));
  GT_STORE_P(value->ptr_34 , (void *) ((void *) aux_ptr));
  if (temp_ptr != 0)
  {
    cursor = 0;
    do
    {
      cursor = cursor + 1;
      *aux_ptr = (s32) ((__INTPTR_TYPE__) (scan_ptr + (*aux_ptr)));
      aux_ptr = (s32 *) (((u8 *) aux_ptr) + 16);
    }
    while (temp_ptr != cursor);
  }
  return;
}
