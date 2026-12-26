/* GT PSP EBOOT 0x003ed298 - leaf helper */
#include "p2r9g_b15_00.h"
#include "../include/gt_fpu.h"
void fn_str_vector_m_fill_insert_003ed298(Arg0Object_9fe6da *object, void *value2, void *value3, Arg3Object_d84765 *object4)
{
  Frame_003ed298 frame;
  u32 *aux_ptr;
  LocalView_p2r9g_b15_00_003ed298_ptr2 *object_ptr;
  u32 *temp_ptr;
  void *cursor;
  void *scan_ptr;
  LocalView_p2r9g_b15_00_003ed298_ptr2 *item_ptr;
  u32 *call_ptr;
  s32 offset;
  LocalView_p2r9g_b15_00_003ed298_ptr2 *node_ptr;
  s32 delta;
  u32 *data_ptr;
  u32 distance;
  u32 *work_ptr;
  u32 word;
  u8 *value2_bytes = (u8 *) value2;
  GT_STORE_P(frame.slot_40[0] , (void *) value3);
  if (value3 != 0)
  {
    data_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
    if (((u32) (((s32) ((u32) ((((u8 *) GT_LOAD_P(void, object->voidptr_8)) - ((u8 *) data_ptr)) >> 2) * 0x38e38e39u)))) < ((u32) ((__UINTPTR_TYPE__) value3)))
    {
      offset = (((u8 *) data_ptr) - ((u8 *) GT_LOAD_P(void, object->voidptr_0))) >> 2;
      distance = offset * 0x38e38e39;
      frame.slot_68 = distance;
      if (((offset * (-0x38e38e39)) + 0x71c71c7U) < ((u32) ((__UINTPTR_TYPE__) value3)))
      {
        FUN_00356ddc(gen_str_004a03c8);
      }
      temp_ptr = (void *) frame.slot_40;
      if (((u32) ((__UINTPTR_TYPE__) value3)) <= distance)
      {
        temp_ptr = &frame.slot_68;
      }
      offset = -4;
      if (distance <= (distance + (*temp_ptr)))
      {
        offset = (distance + (*temp_ptr)) * 0x24;
      }
      cursor = (void *) FUN_00257c20(offset, 4);
      scan_ptr = (void *) FUN_003ece8c(GT_LOAD_P(void, object->voidptr_0), value2, cursor, &frame.slot_6d);
      FUN_003ecef0(scan_ptr, GT_LOAD_P(LocalView_p2r9g_b15_00_003ed298_ptr2, frame.slot_40[0]), object4, &frame.slot_6e);
      scan_ptr = (void *) FUN_003ece8c(value2, GT_LOAD_P(void, object->voidptr_4), (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b15_00_003ed298_ptr2, frame.slot_40[0]))) * 0x24) + scan_ptr, &frame.slot_6f);
      FUN_003ecf4c((void *) ((__INTPTR_TYPE__) object->s32_0), (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_70);
      delta = object->s32_0;
      if (delta != 0)
      {
        thunk_FUN_38c7_00331254(delta, ((((s32) ((__INTPTR_TYPE__) object->s32_8)) - delta) >> 2) << 2, 4);
      }
      GT_STORE_P(object->ptr_8 , (void *) (cursor + offset));
      GT_STORE_P(object->ptr_4 , (void *) scan_ptr);
      GT_STORE_P(object->ptr_0 , (void *) cursor);
    }
    else
    {
      object_ptr = (void *) object4;
      item_ptr = (void *) frame.slot_64;
      do
      {
        word = object_ptr->u32_4;
        item_ptr->u32_0 = object_ptr->u32_0;
        item_ptr->u32_4 = word;
        item_ptr = ((void *) item_ptr) + 8;
        object_ptr = ((void *) object_ptr) + 8;
      }
      while (((void *) (((u8 *) frame.slot_64) + 32)) != item_ptr);
      offset = (((u8 *) data_ptr) - value2_bytes) >> 2;
      GT_STORE_P(frame.slot_64[8] , (LocalView_p2r9g_b15_00_003ed298_ptr2 *) gt_ptr_from_u32(gt_fpu_bits(object4->f32_20)));
      if (((u32) ((__UINTPTR_TYPE__) value3)) < ((u32) (offset * 0x38e38e39)))
      {
        FUN_003ecf5c((u32 *) (((u8 *) data_ptr) + ((((s32) ((__INTPTR_TYPE__) value3)) * (-9)) * 4)), data_ptr, data_ptr, frame.slot_6a);
        object_ptr = (LocalView_p2r9g_b15_00_003ed298_ptr2 *) (((u8 *) data_ptr) + ((((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b15_00_003ed298_ptr2, frame.slot_40[0]))) * (-9)) * 4));
        offset = ((s32) ((u32) ((((u8 *) object_ptr) - value2_bytes) >> 2) * 0x38e38e39u));
        GT_STORE_P(object->ptr_4 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_4)) + (u32) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b15_00_003ed298_ptr2, frame.slot_40[0]))) * 0x24)));
        if (0 < offset)
        {
          item_ptr = (LocalView_p2r9g_b15_00_003ed298_ptr2 *) (((u8 *) data_ptr) + (-4));
          work_ptr = ((void *) object_ptr) + (-4);
          cursor = 0;
          do
          {
            data_ptr = (u32 *) (((u8 *) data_ptr) + (-36));
            object_ptr = ((void *) object_ptr) + (-36);
            scan_ptr = (void *) ((__INTPTR_TYPE__) 3);
            call_ptr = (void *) object_ptr;
            node_ptr = (void *) data_ptr;
            do
            {
              scan_ptr = scan_ptr + (-1);
              node_ptr->u32_0 = *call_ptr;
              aux_ptr = (u32 *) (((u8 *) call_ptr) + 4);
              call_ptr = (u32 *) (((u8 *) call_ptr) + 8);
              node_ptr->u32_4 = *aux_ptr;
              node_ptr = ((void *) node_ptr) + 8;
            }
            while (scan_ptr != ((void *) ((__INTPTR_TYPE__) (-1))));
            word = *work_ptr;
            cursor = cursor + 1;
            work_ptr = (u32 *) (((u8 *) work_ptr) + (-36));
            item_ptr->u32_0 = word;
            item_ptr = ((void *) item_ptr) + (-36);
          }
          while (((u32) offset) != ((u32) ((__UINTPTR_TYPE__) cursor)));
        }
        FUN_003ece34(value2, (void *) (value2_bytes + (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b15_00_003ed298_ptr2, frame.slot_40[0]))) * 0x24)), frame.slot_64);
      }
      else
      {
        FUN_003ecfb4(data_ptr, value3 + (offset * (-0x38e38e39)), frame.slot_64, &frame.slot_6b);
        cursor = GT_LOAD_P(void, object->voidptr_4) + (((s32) ((__INTPTR_TYPE__) (GT_LOAD_P(LocalView_p2r9g_b15_00_003ed298_ptr2, frame.slot_40[0]) + (offset * (-0x38e38e39))))) * 0x24);
        GT_STORE_P(object->ptr_4 , (void *) cursor);
        FUN_003ed00c(value2, data_ptr, cursor, &frame.slot_6c);
        object->s32_4 = object->s32_4 + (offset * 4);
        FUN_003ece34(value2, data_ptr, frame.slot_64);
      }
    }
  }
  return;
}
