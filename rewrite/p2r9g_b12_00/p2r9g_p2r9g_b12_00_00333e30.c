/* GT PSP EBOOT 0x00333e30 - leaf helper */
#include "p2r9g_b12_00.h"
u32 p2r9g_p2r9g_b12_00_00333e30(Arg0Object_67c73a *value, Arg1Object_355925 *object2)
{
  Frame_00333e30 frame;
  LocalView_p2r9g_b12_00_00333e30_ptr *object_ptr;
  s8 *aux_ptr;
  u8 *temp_ptr;
  u8 *call_ptr;
  void *cursor;
  void *scan_ptr;
  u32 offset;
  s8 *data_ptr;
  s8 *work_ptr;
  LocalView_p2r9g_b12_00_00333e30_ptr7 *item_ptr;
  LocalView_p2r9g_b12_00_00333e30_ptr8 *node_ptr;
  u8 word;
  node_ptr = (void *) (&value->s32_14);
  offset = 0;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00333e30_ptr7, value->ptr_18);
  frame.slot_2c = object2->s32_4;
  do
  {
    if (((u32) ((((s32) ((__INTPTR_TYPE__) item_ptr)) - value->s32_14) >> 4)) <= offset)
    {
      scan_ptr = (void *) GT_LOAD_P(void, value->voidptr_c);
      cursor = scan_ptr + 7;
      if ((-1) < ((s32) ((__UINTPTR_TYPE__) scan_ptr)))
      {
        cursor = scan_ptr;
      }
      word = ((u8) (((s32) ((u32) (*(((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00333e30_1, object2->ptr_0)) + ((s32) ((__UINTPTR_TYPE__) cursor) >> 3))))) >> (GenSrem((s32) ((__INTPTR_TYPE__) scan_ptr), 8) & 0x1fU))) & 1;
      GT_STORE_P(frame.slot_30 , 0);
      if (0 < frame.slot_2c)
      {
        GT_STORE_P(frame.slot_30 , (void *) FUN_0036061c(frame.slot_2c));
        if (frame.slot_2c < 1)
        {
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00333e30_ptr7, value->ptr_18);
        }
        else
        {
          scan_ptr = 0;
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00333e30_1, object2->ptr_0);
          while (1)
          {
            temp_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) cursor) + (u32) (__UINTPTR_TYPE__) scan_ptr));
            call_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, frame.slot_30)) + (u32) (__UINTPTR_TYPE__) scan_ptr));
            scan_ptr = scan_ptr + 1;
            *call_ptr = *temp_ptr;
            if (((u32) frame.slot_2c) <= ((u32) ((__UINTPTR_TYPE__) scan_ptr)))
              break;
            cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00333e30_1, object2->ptr_0);
          }

          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00333e30_ptr7, value->ptr_18);
        }
      }
      frame.slot_27 = 0;
      frame.slot_24 = 0;
      frame.slot_28 = word;
      if (item_ptr == GT_LOAD_P(void, value->voidptr_1c))
      {
        fn_str_vector_m_insert_aux_0044c86c(node_ptr, item_ptr, &frame.slot_30);
      }
      else
      {
        if (item_ptr == 0)
        {
          cursor = 0;
        }
        else
        {
          item_ptr->s32_4 = 0;
          item_ptr->s32_0 = 0;
          item_ptr->s32_4 = frame.slot_2c;
          if (0 < frame.slot_2c)
          {
            cursor = (void *) FUN_e85b_0036061c((void *) ((__INTPTR_TYPE__) frame.slot_2c));
            GT_STORE_P(item_ptr->ptr_0 , (void *) cursor);
            if (0 < item_ptr->s32_4)
            {
              cursor = 0;
              do
              {
                temp_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, frame.slot_30)) + (u32) (__UINTPTR_TYPE__) cursor));
                call_ptr = ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, item_ptr->voidptr_0))) + cursor;
                cursor = cursor + 1;
                *call_ptr = *temp_ptr;
              }
              while (((s32) (__INTPTR_TYPE__) (cursor)) < ((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, item_ptr->voidptr_4))));
            }
          }
          item_ptr->u8_8 = frame.slot_28;
          item_ptr->s32_c = frame.slot_24;
          item_ptr->u8_9 = frame.slot_27;
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00333e30_ptr7, value->ptr_18);
        }
        GT_STORE_P(value->ptr_18 , (void *) (cursor + 0x10));
      }
      if (GT_LOAD_P(void, frame.slot_30) == 0)
      {
        cursor = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
      }
      else
      {
        thunk_FUN_e99b_00360654(gt_u32_from_ptr(GT_LOAD_P(void, frame.slot_30)));
        cursor = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
      }
      return ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00333e30_ptr7, value->ptr_18)) - ((u8 *) cursor)) >> 4) - 1;
    }
    object_ptr = (void *) (((u8 *) GT_LOAD_P(void, node_ptr->voidptr_0)) + (offset * 0x10));
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
    if (((u32) ((__UINTPTR_TYPE__) cursor)) == ((u32) frame.slot_2c))
    {
      if (((s32) (((u32) ((__UINTPTR_TYPE__) cursor)))) < 1)
      {
        return offset;
      }
      work_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
      if ((*work_ptr) == GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00333e30_1, object2->ptr_0)->s8_0)
      {
        scan_ptr = (void *) ((__INTPTR_TYPE__) 1);
        do
        {
          aux_ptr = (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_00333e30_1, object2->ptr_0)) + (u32) (__UINTPTR_TYPE__) scan_ptr)));
          data_ptr = ((u32) ((__UINTPTR_TYPE__) work_ptr)) + scan_ptr;
          if (cursor == scan_ptr)
          {
            return offset;
          }
          scan_ptr = scan_ptr + 1;
        }
        while ((*aux_ptr) == (*data_ptr));
      }
    }
    offset = offset + 1;
  }
  while (1);
}
