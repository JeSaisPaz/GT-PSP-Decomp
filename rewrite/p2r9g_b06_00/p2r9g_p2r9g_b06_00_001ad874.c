/* GT PSP EBOOT 0x001ad874 - leaf helper */
#include "p2r9g_b06_00.h"
void p2r9g_p2r9g_b06_00_001ad874(u32 value, Arg3Object_c58012 *object2, s32 value3, Arg3Object_c58012 *object4)
{
  Frame_001ad874 frame;
  u8 word;
  void *elem_ptr;
  LocalView_p2r9g_b06_00_001ad874_tmp2 *object_ptr;
  void *temp_ptr;
  s32 state;
  LocalView_p2r9g_b06_00_001ad874_ptr *item_ptr;
  LocalView_p2r9g_b06_00_001ad874_ptr2 *node_ptr;
  LocalView_p2r9g_b06_00_001ad874_ptr3 *record_ptr;
  void *cursor;
  void *scan_ptr;
  void *data_ptr;
  u32 offset;
  void *work_ptr;
  s32 delta;
  void *walk_ptr;
  void *offset_ptr;
  void *state_ptr;
  GT_STORE_P(frame.slot_4c , 0);
  offset = (object4->s32_4 - object4->s32_0) >> 2;
  GT_STORE_P(frame.slot_50 , 0);
  GT_STORE_P(frame.slot_48 , 0);
  or_reserve_003f78dc(&frame.slot_50, offset);
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr3, frame.slot_4c);
  if (offset != 0)
  {
    scan_ptr = 0;
    object_ptr = (void *) GT_LOAD_P(void, object4->voidptr_0);
    while (1)
    {
      elem_ptr = (void *) GT_LOAD_P(void, object4->voidptr_0) + (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 4);
      object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) elem_ptr));
      if ((object_ptr->u32_60 & 0x80) == 0)
      {
        if (((void *) record_ptr) == GT_LOAD_P(s32, frame.slot_48))
        {
          fn_str_vector_m_insert_aux_003f79d8(&frame.slot_50, record_ptr, (void *) elem_ptr);
          record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr3, frame.slot_4c);
        }
        else
        {
          if (record_ptr == 0)
          {
            GT_STORE_P(frame.slot_4c , 0);
          }
          else
          {
            GT_STORE_P(record_ptr->ptr_0 , (void *) ((void *) object_ptr));
          }
          GT_STORE_P(frame.slot_4c , (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr3, frame.slot_4c)) + 4));
          record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr3, frame.slot_4c);
        }
      }
      scan_ptr = scan_ptr + 1;
      if (offset <= ((u32) ((__UINTPTR_TYPE__) scan_ptr)))
        break;
      object_ptr = (void *) GT_LOAD_P(void, object4->voidptr_0);
    }

  }
  if (((void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_50)) != record_ptr)
  {
    GT_STORE_P(frame.slot_44 , 0);
    GT_STORE_P(frame.slot_40 , 0);
    GT_STORE_P(frame.slot_3c , 0);
    FUN_003304e0(gen_arru8_004f0aa4);
    if (((void *) (&frame.slot_44)) != object2)
    {
      FUN_003f7b38(&frame.slot_44, object2);
    }
    FUN_0033057c(gen_arru8_004f0aa4);
    GT_STORE_P(frame.slot_38 , 0);
    scan_ptr = (void *) ((__INTPTR_TYPE__) (((((u8 *) GT_LOAD_P(void, frame.slot_40)) - ((u8 *) GT_LOAD_P(void, frame.slot_44))) >> 2) + ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr3, frame.slot_4c)) - ((u8 *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_50))) >> 2)));
    data_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 8));
    GT_STORE_P(frame.slot_34 , 0);
    GT_STORE_P(frame.slot_30 , 0);
    GT_STORE_P(frame.slot_38 , (LocalView_p2r9g_b06_00_001ad874_ptr2 *) FUN_00257c20(data_ptr, 4));
    GT_STORE_P(frame.slot_30 , (LocalView_p2r9g_b06_00_001ad874_ptr2 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_38)) + (u32) (__UINTPTR_TYPE__) data_ptr))));
    frame.slot_58 = 0;
    frame.slot_54 = 0;
    GT_STORE_P(frame.slot_34 , (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_38));
    FUN_003f5240(GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_38), scan_ptr, &frame.slot_58, &frame.slot_5d);
    work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_38);
    walk_ptr = 0;
    offset = 0;
    offset_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) GT_LOAD_P(void, frame.slot_40)) - ((u8 *) GT_LOAD_P(void, frame.slot_44))));
    data_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) data_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_38))));
    cursor = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) offset_ptr)) >> 2));
    while (1)
    {
      state_ptr = (void *) ((__INTPTR_TYPE__) (offset * 4));
      word = ((u32) (((u32) ((__UINTPTR_TYPE__) offset_ptr)) >> 2)) <= offset;
      offset = offset + 1;
      if (word)
        break;
      state = *((s32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) state_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, frame.slot_44))))));
      state_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) walk_ptr)) << 3));
      offset_ptr = walk_ptr;
      if (state == value3)
      {
        offset_ptr = walk_ptr + ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr3, frame.slot_4c)) - ((u8 *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_50))) >> 2);
        state_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) offset_ptr)) * 8));
        cursor = walk_ptr;
      }
      GT_STORE_P(((GT_PTR32(void) *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_38)) + (u32) (__UINTPTR_TYPE__) state_ptr))))[1], (void *) offset_ptr);
      walk_ptr = offset_ptr + 1;
      *((s32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_38)) + (u32) (__UINTPTR_TYPE__) state_ptr)))) = state;
      offset_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) GT_LOAD_P(void, frame.slot_40)) - ((u8 *) GT_LOAD_P(void, frame.slot_44))));
    }

    offset_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) << 3));
    offset = 0;
    while (1)
    {
      node_ptr = (LocalView_p2r9g_b06_00_001ad874_ptr2 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) offset_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_38)))));
      word = ((u32) ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr3, frame.slot_4c)) - ((u8 *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_50))) >> 2)) <= offset;
      record_ptr = (LocalView_p2r9g_b06_00_001ad874_ptr3 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_50)) + (offset * 4));
      offset_ptr = offset_ptr + 8;
      offset = offset + 1;
      if (word)
        break;
      walk_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
      GT_STORE_P(node_ptr->ptr_4 , (void *) cursor);
      cursor = cursor + 1;
      GT_STORE_P(node_ptr->ptr_0 , (void *) walk_ptr);
    }

    GT_STORE_P(frame.slot_34 , (void *) data_ptr);
    FUN_003f533c(frame.slot_2c, GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_38), data_ptr);
    if (frame.slot_24 == 0)
    {
      FUN_003f68f8(work_ptr, data_ptr, data_ptr);
    }
    else
    {
      FUN_003f6640(work_ptr, data_ptr, frame.slot_24, frame.slot_28, data_ptr);
    }
    delta = frame.slot_24 + (frame.slot_28 * 8);
    for (state = frame.slot_24; state != delta; state = state + 8)
    {
    }

    FUN_003f4b58((void *) ((__INTPTR_TYPE__) frame.slot_24));
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr3, frame.slot_4c);
    if (((void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_50)) != GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr3, frame.slot_4c))
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_50);
      do
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr, node_ptr->ptr_0);
        node_ptr = (void *) (&node_ptr->ptr_4);
        GT_LOAD_FN(Vcall_001ad874_1, GT_LOAD_P(Vtable_001ad874_ptr, item_ptr->ptr_0)->ptr_160)(item_ptr, value);
      }
      while (((void *) record_ptr) != node_ptr);
    }
    FUN_003304e0(gen_arru8_004f0aa4);
    offset = (object2->s32_4 - object2->s32_0) >> 2;
    frame.slot_5c = 0;
    if (((u32) ((__UINTPTR_TYPE__) scan_ptr)) < offset)
    {
      FUN_003f5b6c(object2, object2->s32_0 + (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 4), gt_ptr_from_u32(*((u32 *) (((u8 *) object2) + 0x4))));
    }
    else
    {
      fn_str_vector_m_fill_insert_003f768c(object2, object2->s32_4, (void *) (((u8 *) scan_ptr) - offset), &frame.slot_5c);
    }
    offset = 0;
    if (scan_ptr != 0)
    {
      do
      {
        cursor = (void *) ((__INTPTR_TYPE__) (offset * 8));
        delta = offset * 4;
        offset = offset + 1;
        *((u32 *) (delta + GT_LOAD_P(void, object2->voidptr_0))) = *((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) cursor) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_38))))));
      }
      while (((u32) ((__UINTPTR_TYPE__) scan_ptr)) != offset);
    }
    FUN_0033057c(gen_arru8_004f0aa4);
    FUN_003f4bc4(GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_38), GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_34), &frame.slot_5e);
    if (GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_38) != 0)
    {
      thunk_FUN_00331254(GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_38), ((((u8 *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_30)) - ((u8 *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_38))) >> 3) << 3, 4);
    }
    FUN_003f4b48(GT_LOAD_P(void, frame.slot_44), GT_LOAD_P(void, frame.slot_40), &frame.slot_5f);
    if (GT_LOAD_P(void, frame.slot_44) == 0)
    {
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr3, frame.slot_4c);
    }
    else
    {
      thunk_FUN_00331254(GT_LOAD_P(void, frame.slot_44), ((((u8 *) GT_LOAD_P(void, frame.slot_3c)) - ((u8 *) GT_LOAD_P(void, frame.slot_44))) >> 2) << 2, 4);
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr3, frame.slot_4c);
    }
  }
  FUN_003f4b48(GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_50), record_ptr, &frame.slot_60);
  if (GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_50) != 0)
  {
    thunk_FUN_00331254(GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_50), ((((u8 *) GT_LOAD_P(s32, frame.slot_48)) - ((u8 *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ad874_ptr2, frame.slot_50))) >> 2) << 2, 4);
  }
  return;
}
