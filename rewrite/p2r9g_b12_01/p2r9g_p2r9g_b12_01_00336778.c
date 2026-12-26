/* GT PSP EBOOT 0x00336778 - leaf helper */
#include "p2r9g_b12_01.h"
void p2r9g_p2r9g_b12_01_00336778(s32 *object, Arg1Object_8725f8 *object2)
{
  Frame_00336778 frame;
  u8 word;
  LocalView_p2r9g_b12_01_00336778_tmp *object_ptr;
  u32 result;
  u8 *cursor;
  u8 *scan_ptr;
  u8 *aux_ptr;
  u8 *temp_ptr;
  u8 *call_ptr;
  LocalView_p2r9g_b12_01_00336778_tmp3 *item_ptr;
  GT_PTR32(u32) *data_ptr;
  LocalView_p2r9g_b12_01_00336778_tmp4 *node_ptr;
  GT_PTR32(u32) *work_ptr;
  GT_PTR32(u32) *state_ptr;
  LocalView_p2r9g_b12_01_00336778_ptr9 *record_ptr;
  LocalView_p2r9g_b12_01_00336778_ptr10 *owner_ptr;
  u8 *walk_ptr;
  GT_PTR32(u32) *value_ptr;
  LocalView_p2r9g_b12_01_00336778_ptr13 *target_ptr;
  GT_STORE_P(frame.slot_8c , (void *) (&frame.slot_90));
  GT_STORE_P(frame.slot_90 , (void *) (&frame.slot_90));
  GT_STORE_P(frame.slot_40 , (void *) object);
  object_ptr = (void *) FUN_00331da0(0x1c);
  if (object_ptr != ((void *) ((__INTPTR_TYPE__) (-8))))
  {
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, object2->ptr_10);
    word = object2->u8_0;
    result = object2->u32_8;
    object_ptr->u32_c = object2->u32_4;
    object_ptr->u32_10 = result;
    object_ptr->u8_8 = word;
    object_ptr->u32_14 = 0;
    GT_STORE_P(object_ptr->ptr_18 , (void *) ((void *) node_ptr));
    if (node_ptr != 0)
    {
      result = FUN_0036061c(node_ptr);
      object_ptr->u32_14 = result;
      if (0 < object_ptr->s32_18)
      {
        item_ptr = 0;
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, object2->ptr_c);
        while (1)
        {
          cursor = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) item_ptr) + (u32) (__UINTPTR_TYPE__) node_ptr));
          aux_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) item_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, object_ptr->voidptr_14))));
          item_ptr = ((void *) item_ptr) + 1;
          *aux_ptr = *cursor;
          if (((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, object_ptr->voidptr_18))) <= ((s32) (__INTPTR_TYPE__) (((void *) item_ptr))))
            break;
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, object2->ptr_c);
        }

      }
    }
  }
  FUN_00358078(object_ptr, &frame.slot_90);
  if (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b12_01_NestedView_00336778_1, frame.slot_40)->voidptr_0) != GT_LOAD_P(LocalView_p2r9g_b12_01_NestedView_00336778_1, frame.slot_40))
  {
    GT_STORE_P(frame.slot_88 , (void *) (&frame.slot_88));
    GT_STORE_P(frame.slot_84 , (void *) (&frame.slot_88));
    GT_STORE_P(frame.slot_5c , (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b12_01_NestedView_00336778_1, frame.slot_40)->voidptr_0));
    do
    {
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_5c);
      GT_STORE_P(frame.slot_80 , (void *) (&frame.slot_80));
      GT_STORE_P(frame.slot_7c , (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_ptr13, frame.slot_80));
      object_ptr = (void *) FUN_00331da0(0x1c);
      if (object_ptr != ((void *) ((__INTPTR_TYPE__) (-8))))
      {
        object_ptr->s32_10 = record_ptr->s32_10;
        node_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_c);
        object_ptr->s8_8 = (s8) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_5c))[2];
        record_ptr = (LocalView_p2r9g_b12_01_00336778_ptr9 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_5c)) + 20);
        GT_STORE_P(object_ptr->ptr_c , (void *) ((void *) node_ptr));
        object_ptr->u32_18 = 0;
        node_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_5c))[6]);
        object_ptr->u32_14 = 0;
        GT_STORE_P(object_ptr->ptr_18 , (void *) ((void *) node_ptr));
        if (node_ptr != 0)
        {
          result = FUN_f5f9_0036061c(GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, object_ptr->ptr_18));
          object_ptr->u32_14 = result;
          if (0 < object_ptr->s32_18)
          {
            item_ptr = 0;
            node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, record_ptr->ptr_0);
            while (1)
            {
              cursor = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) item_ptr) + (u32) (__UINTPTR_TYPE__) node_ptr));
              aux_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) item_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, object_ptr->voidptr_14))));
              item_ptr = ((void *) item_ptr) + 1;
              *aux_ptr = *cursor;
              if (((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, object_ptr->voidptr_18))) <= ((s32) (__INTPTR_TYPE__) (((void *) item_ptr))))
                break;
              node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, record_ptr->ptr_0);
            }

          }
        }
      }
      FUN_00358078(object_ptr, &frame.slot_80);
      GT_STORE_P(frame.slot_78 , (void *) (&frame.slot_78));
      GT_STORE_P(frame.slot_60 , (void *) GT_LOAD_P(s32, frame.slot_90));
      GT_STORE_P(frame.slot_74 , (void *) GT_LOAD_P(GT_PTR32(GT_PTR32(u32)), frame.slot_78));
      if ((&frame.slot_90) != ((void *) GT_LOAD_P(s32, frame.slot_90)))
      {
        do
        {
          record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_60);
          GT_STORE_P(frame.slot_70 , (void *) (&frame.slot_70));
          GT_STORE_P(frame.slot_6c , (void *) GT_LOAD_P(GT_PTR32(GT_PTR32(u32)), frame.slot_70));
          if (((void *) (&frame.slot_80)) != ((void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_ptr13, frame.slot_80)))
          {
            target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_ptr13, frame.slot_80);
            do
            {
              state_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_c);
              object_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_c);
              if (((s32) (__INTPTR_TYPE__) (((void *) state_ptr))) < ((s32) (__INTPTR_TYPE__) (((void *) object_ptr))))
              {
                if (((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, target_ptr->voidptr_10))) < ((s32) (__INTPTR_TYPE__) (((void *) object_ptr))))
                {
                  object_ptr = (void *) FUN_00331da0(0x1c);
                  if (object_ptr != ((void *) ((__INTPTR_TYPE__) (-8))))
                  {
                    item_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_10);
                    node_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_60))[2]);
                    object_ptr->s32_c = record_ptr->s32_c;
                    GT_STORE_P(object_ptr->ptr_10 , (void *) ((void *) item_ptr));
                    owner_ptr = (LocalView_p2r9g_b12_01_00336778_ptr10 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_60)) + 20);
                    object_ptr->s8_8 = (s8) ((__INTPTR_TYPE__) node_ptr);
                    object_ptr->u32_18 = 0;
                    node_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_60))[6]);
                    object_ptr->u32_14 = 0;
                    GT_STORE_P(object_ptr->ptr_18 , (void *) ((void *) node_ptr));
                    if (node_ptr != 0)
                    {
                      result = FUN_f5f9_0036061c(GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, object_ptr->ptr_18));
                      object_ptr->u32_14 = result;
                      if (0 < object_ptr->s32_18)
                      {
                        item_ptr = 0;
                        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, owner_ptr->ptr_0);
                        while (1)
                        {
                          cursor = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) node_ptr) + (u32) (__UINTPTR_TYPE__) item_ptr));
                          aux_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object_ptr->voidptr_14)) + (u32) (__UINTPTR_TYPE__) item_ptr));
                          item_ptr = ((void *) item_ptr) + 1;
                          *aux_ptr = *cursor;
                          if (((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, object_ptr->voidptr_18))) <= ((s32) (__INTPTR_TYPE__) (((void *) item_ptr))))
                            break;
                          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, owner_ptr->ptr_0);
                        }

                      }
                    }
                  }
                  FUN_00358078(object_ptr, &frame.slot_78);
                  object_ptr = (void *) FUN_00331da0(0x1c);
                  if (object_ptr != ((void *) ((__INTPTR_TYPE__) (-8))))
                  {
                    word = target_ptr->u8_8;
                    state_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_c);
                    GT_STORE_P(object_ptr->ptr_10 , (void *) GT_LOAD_P(void, target_ptr->voidptr_10));
                    GT_STORE_P(object_ptr->ptr_c , (void *) ((void *) state_ptr));
                    object_ptr->u8_8 = word;
                    object_ptr->u32_18 = 0;
                    state_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_18);
                    object_ptr->u32_14 = 0;
                    GT_STORE_P(object_ptr->ptr_18 , (void *) ((void *) state_ptr));
                    if (0 < ((s32) ((__INTPTR_TYPE__) state_ptr)))
                    {
                      result = FUN_f5f9_0036061c(GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, object_ptr->ptr_18));
                      object_ptr->u32_14 = result;
                      if (0 < object_ptr->s32_18)
                      {
                        node_ptr = 0;
                        state_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_14);
                        while (1)
                        {
                          cursor = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) node_ptr) + (u32) (__UINTPTR_TYPE__) state_ptr));
                          aux_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object_ptr->voidptr_14)) + (u32) (__UINTPTR_TYPE__) node_ptr));
                          node_ptr = ((void *) node_ptr) + 1;
                          *aux_ptr = *cursor;
                          if (((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, object_ptr->voidptr_18))) <= ((s32) (__INTPTR_TYPE__) (((void *) node_ptr))))
                            break;
                          state_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_14);
                        }

                      }
                    }
                  }
                  goto label_1;
                }
                if (record_ptr->s32_10 < ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, target_ptr->voidptr_10))))
                {
                  work_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_18);
                  cursor = 0;
                  if (0 < ((s32) ((__INTPTR_TYPE__) work_ptr)))
                  {
                    cursor = (void *) FUN_91c7_0036061c(work_ptr);
                    value_ptr = 0;
                    do
                    {
                      temp_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) cursor + (u32) (__UINTPTR_TYPE__) value_ptr));
                      aux_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) value_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, target_ptr->voidptr_14))));
                      value_ptr = (GT_PTR32(u32) *) (((u8 *) value_ptr) + 1);
                      *temp_ptr = *aux_ptr;
                    }
                    while (work_ptr != value_ptr);
                  }
                  node_ptr = (void *) FUN_00331da0(0x1c);
                  if (node_ptr != ((void *) ((__INTPTR_TYPE__) (-8))))
                  {
                    GT_STORE_P(node_ptr->ptr_10 , (void *) (((void *) object_ptr) + (-1)));
                    GT_STORE_P(node_ptr->ptr_c , (void *) state_ptr);
                    node_ptr->u8_8 = 0;
                    node_ptr->u32_14 = 0;
                    GT_STORE_P(node_ptr->ptr_18 , (void *) ((void *) work_ptr));
                    if (0 < ((s32) ((__INTPTR_TYPE__) work_ptr)))
                    {
                      result = FUN_0036061c(work_ptr);
                      node_ptr->u32_14 = result;
                      if (0 < node_ptr->s32_18)
                      {
                        object_ptr = 0;
                        aux_ptr = cursor;
                        do
                        {
                          *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) object_ptr)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, node_ptr->voidptr_14)))))) = *aux_ptr;
                          object_ptr = (LocalView_p2r9g_b12_01_00336778_tmp *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) object_ptr)) + 1));
                          aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) object_ptr))));
                        }
                        while (((s32) (__INTPTR_TYPE__) (((void *) object_ptr))) < ((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(void, node_ptr->voidptr_18)))));
                      }
                    }
                  }
                  FUN_00358078(node_ptr, &frame.slot_70);
                  if (cursor != 0)
                  {
                    thunk_FUN_00360654(cursor);
                  }
                  object_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_10);
                  state_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_18);
                  work_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_10);
                  cursor = 0;
                  if (0 < ((s32) ((__INTPTR_TYPE__) state_ptr)))
                  {
                    cursor = (void *) FUN_91c7_0036061c(state_ptr);
                    value_ptr = 0;
                    do
                    {
                      temp_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((s32) ((__INTPTR_TYPE__) value_ptr))));
                      aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) value_ptr)) + ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, target_ptr->voidptr_14)))));
                      value_ptr = (GT_PTR32(u32) *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) value_ptr)) + 1));
                      *temp_ptr = *aux_ptr;
                    }
                    while (state_ptr != value_ptr);
                  }
                  node_ptr = (void *) FUN_00331da0(0x1c);
                  if (((u32) ((__UINTPTR_TYPE__) node_ptr)) != (-8))
                  {
                    GT_STORE_P(node_ptr->ptr_10 , (void *) work_ptr);
                    GT_STORE_P(node_ptr->ptr_c , (LocalView_p2r9g_b12_01_00336778_tmp *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) object_ptr)) + 1)));
                    node_ptr->u8_8 = 0;
                    node_ptr->u32_14 = 0;
                    GT_STORE_P(node_ptr->ptr_18 , (void *) ((void *) state_ptr));
                    if (0 < ((s32) ((__INTPTR_TYPE__) state_ptr)))
                    {
                      result = FUN_0036061c(state_ptr);
                      node_ptr->u32_14 = result;
                      if (0 < node_ptr->s32_18)
                      {
                        object_ptr = 0;
                        aux_ptr = cursor;
                        do
                        {
                          *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, node_ptr->voidptr_14))) + ((u32) ((__UINTPTR_TYPE__) object_ptr))))) = *aux_ptr;
                          object_ptr = (LocalView_p2r9g_b12_01_00336778_tmp *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) object_ptr)) + 1));
                          aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) object_ptr))));
                        }
                        while (((s32) (__INTPTR_TYPE__) (((void *) ((void *) object_ptr)))) < ((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(void, node_ptr->voidptr_18)))));
                      }
                    }
                  }
                  FUN_00358078(node_ptr, &frame.slot_70);
                  if (cursor == 0)
                  {
                    GT_STORE_P(frame.slot_50 , (void *) GT_LOAD_P(void, record_ptr->voidptr_c));
                  }
                  else
                  {
                    thunk_FUN_00360654(cursor);
                    GT_STORE_P(frame.slot_50 , (void *) GT_LOAD_P(void, record_ptr->voidptr_c));
                  }
                  state_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_18);
                  cursor = 0;
                  walk_ptr = 0;
                  object_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_10);
                  if (0 < ((s32) ((__INTPTR_TYPE__) state_ptr)))
                  {
                    walk_ptr = (void *) FUN_91c7_0036061c(state_ptr);
                    work_ptr = 0;
                    do
                    {
                      call_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) walk_ptr)) + ((s32) ((__INTPTR_TYPE__) work_ptr))));
                      scan_ptr = (u8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) work_ptr)) + ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, target_ptr->voidptr_14)))));
                      work_ptr = (GT_PTR32(u32) *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) work_ptr)) + 1));
                      *call_ptr = *scan_ptr;
                    }
                    while (state_ptr != work_ptr);
                    work_ptr = 0;
                    scan_ptr = walk_ptr;
                    do
                    {
                      call_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, record_ptr->voidptr_14))) + ((s32) ((__INTPTR_TYPE__) work_ptr))));
                      work_ptr = (GT_PTR32(u32) *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) work_ptr)) + 1));
                      *scan_ptr = (~(*call_ptr)) & (*scan_ptr);
                      scan_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) scan_ptr)) + 1));
                    }
                    while (state_ptr != work_ptr);
                    cursor = (void *) FUN_91c7_0036061c(work_ptr);
                    work_ptr = 0;
                    do
                    {
                      scan_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) walk_ptr)) + ((s32) ((__INTPTR_TYPE__) work_ptr))));
                      call_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((s32) ((__INTPTR_TYPE__) work_ptr))));
                      work_ptr = (GT_PTR32(u32) *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) work_ptr)) + 1));
                      *call_ptr = *scan_ptr;
                    }
                    while (state_ptr != work_ptr);
                  }
                  node_ptr = (void *) FUN_00331da0(0x1c);
                  if (((u32) ((__UINTPTR_TYPE__) node_ptr)) != (-8))
                  {
                    GT_STORE_P(node_ptr->ptr_10 , (void *) object_ptr);
                    node_ptr->u8_8 = 0;
                    GT_STORE_P(node_ptr->ptr_c , (void *) GT_LOAD_P(void, frame.slot_50));
                    node_ptr->u32_14 = 0;
                    GT_STORE_P(node_ptr->ptr_18 , (void *) ((void *) state_ptr));
                    if (0 < ((s32) ((__INTPTR_TYPE__) state_ptr)))
                    {
                      result = FUN_0036061c(state_ptr);
                      node_ptr->u32_14 = result;
                      if (0 < node_ptr->s32_18)
                      {
                        object_ptr = 0;
                        aux_ptr = cursor;
                        do
                        {
                          *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, node_ptr->voidptr_14))) + ((u32) ((__UINTPTR_TYPE__) object_ptr))))) = *aux_ptr;
                          object_ptr = ((void *) object_ptr) + 1;
                          aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) object_ptr))));
                        }
                        while (((s32) (__INTPTR_TYPE__) (((void *) ((void *) object_ptr)))) < ((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(void, node_ptr->voidptr_18)))));
                      }
                    }
                  }
                  FUN_00358078(node_ptr, &frame.slot_88);
                  if (cursor != 0)
                  {
                    thunk_FUN_00360654(cursor);
                  }
                  if (walk_ptr == 0)
                  {
                    target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_ptr13, target_ptr->ptr_0);
                  }
                  else
                  {
                    thunk_FUN_00360654(walk_ptr);
                    target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_ptr13, target_ptr->ptr_0);
                  }
                }
                else
                {
                  work_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_18);
                  cursor = 0;
                  if (0 < ((s32) ((__INTPTR_TYPE__) work_ptr)))
                  {
                    cursor = (void *) FUN_91c7_0036061c(work_ptr);
                    value_ptr = 0;
                    do
                    {
                      temp_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) cursor + (u32) (__UINTPTR_TYPE__) value_ptr));
                      aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) value_ptr)) + ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, target_ptr->voidptr_14)))));
                      value_ptr = (GT_PTR32(u32) *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) value_ptr)) + 1));
                      *temp_ptr = *aux_ptr;
                    }
                    while (work_ptr != value_ptr);
                  }
                  node_ptr = (void *) FUN_00331da0(0x1c);
                  if (((u32) ((__UINTPTR_TYPE__) node_ptr)) != (-8))
                  {
                    GT_STORE_P(node_ptr->ptr_10 , ((void *) object_ptr) + (-1));
                    GT_STORE_P(node_ptr->ptr_c , (void *) state_ptr);
                    node_ptr->u8_8 = 0;
                    node_ptr->u32_14 = 0;
                    GT_STORE_P(node_ptr->ptr_18 , (void *) ((void *) work_ptr));
                    if (0 < ((s32) ((__INTPTR_TYPE__) work_ptr)))
                    {
                      result = FUN_0036061c(work_ptr);
                      node_ptr->u32_14 = result;
                      if (0 < node_ptr->s32_18)
                      {
                        object_ptr = 0;
                        aux_ptr = cursor;
                        do
                        {
                          *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, node_ptr->voidptr_14))) + ((u32) ((__UINTPTR_TYPE__) object_ptr))))) = *aux_ptr;
                          object_ptr = ((void *) object_ptr) + 1;
                          aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) object_ptr))));
                        }
                        while (((s32) (__INTPTR_TYPE__) (((void *) ((void *) object_ptr)))) < ((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(void, node_ptr->voidptr_18)))));
                      }
                    }
                  }
                  FUN_00358078(node_ptr, &frame.slot_70);
                  if (cursor != 0)
                  {
                    thunk_FUN_00360654(cursor);
                  }
                  GT_STORE_P(frame.slot_44 , (void *) (((u8 *) target_ptr) + 8));
                  state_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_18);
                  cursor = 0;
                  frame.slot_4c = record_ptr->s32_c;
                  walk_ptr = 0;
                  work_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_10);
                  if (0 < ((s32) ((__INTPTR_TYPE__) state_ptr)))
                  {
                    walk_ptr = (void *) FUN_91c7_0036061c(state_ptr);
                    value_ptr = 0;
                    do
                    {
                      call_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) walk_ptr + (u32) (__UINTPTR_TYPE__) value_ptr));
                      scan_ptr = (u8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, target_ptr->voidptr_14))) + ((s32) ((__INTPTR_TYPE__) value_ptr))));
                      value_ptr = (GT_PTR32(u32) *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) value_ptr)) + 1));
                      *call_ptr = *scan_ptr;
                    }
                    while (state_ptr != value_ptr);
                    value_ptr = 0;
                    scan_ptr = walk_ptr;
                    do
                    {
                      call_ptr = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, record_ptr->voidptr_14)) + (u32) (__UINTPTR_TYPE__) value_ptr));
                      value_ptr = (GT_PTR32(u32) *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) value_ptr)) + 1));
                      *scan_ptr = (~(*call_ptr)) & (*scan_ptr);
                      scan_ptr = scan_ptr + 1;
                    }
                    while (state_ptr != value_ptr);
                    cursor = (void *) FUN_91c7_0036061c(value_ptr);
                    value_ptr = 0;
                    do
                    {
                      scan_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) walk_ptr + (u32) (__UINTPTR_TYPE__) value_ptr));
                      call_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) cursor + (u32) (__UINTPTR_TYPE__) value_ptr));
                      value_ptr = (GT_PTR32(u32) *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) value_ptr)) + 1));
                      *call_ptr = *scan_ptr;
                    }
                    while (state_ptr != value_ptr);
                  }
                  object_ptr = (void *) FUN_00331da0(0x1c);
                  if (((u32) ((__UINTPTR_TYPE__) object_ptr)) != (-8))
                  {
                    GT_STORE_P(object_ptr->ptr_10 , (void *) ((void *) work_ptr));
                    object_ptr->u8_8 = 0;
                    object_ptr->s32_c = frame.slot_4c;
                    object_ptr->u32_14 = 0;
                    GT_STORE_P(object_ptr->ptr_18 , (void *) ((void *) state_ptr));
                    if (0 < ((s32) ((__INTPTR_TYPE__) state_ptr)))
                    {
                      result = FUN_0036061c(state_ptr);
                      object_ptr->u32_14 = result;
                      if (0 < object_ptr->s32_18)
                      {
                        node_ptr = 0;
                        aux_ptr = cursor;
                        do
                        {
                          *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, object_ptr->voidptr_14))) + ((u32) ((__UINTPTR_TYPE__) node_ptr))))) = *aux_ptr;
                          node_ptr = ((void *) node_ptr) + 1;
                          aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) node_ptr))));
                        }
                        while (((s32) (__INTPTR_TYPE__) (((void *) ((void *) node_ptr)))) < ((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(void, object_ptr->voidptr_18)))));
                      }
                    }
                  }
                  FUN_00358078(object_ptr, &frame.slot_88);
                  if (cursor != 0)
                  {
                    thunk_FUN_00360654(cursor);
                  }
                  if (walk_ptr != 0)
                  {
                    thunk_FUN_00360654(walk_ptr);
                  }
                  object_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_10);
                  state_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_ptr13, frame.slot_44))[2]);
                  if (((s32) (__INTPTR_TYPE__) (((void *) state_ptr))) < ((s32) (__INTPTR_TYPE__) (((void *) object_ptr))))
                  {
                    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp, record_ptr->ptr_18);
                    cursor = 0;
                    if (node_ptr != 0)
                    {
                      cursor = (void *) FUN_91c7_0036061c(node_ptr);
                      item_ptr = 0;
                      do
                      {
                        temp_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) item_ptr))));
                        aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, record_ptr->voidptr_14))) + ((u32) ((__UINTPTR_TYPE__) item_ptr))));
                        item_ptr = ((void *) item_ptr) + 1;
                        *temp_ptr = *aux_ptr;
                      }
                      while (((void *) node_ptr) != item_ptr);
                    }
                    item_ptr = (void *) FUN_00331da0(0x1c);
                    if (((u32) ((__UINTPTR_TYPE__) item_ptr)) != (-8))
                    {
                      GT_STORE_P(item_ptr->ptr_10 , (void *) ((void *) object_ptr));
                      item_ptr->s32_c = ((s32) ((__INTPTR_TYPE__) state_ptr)) + 1;
                      item_ptr->u8_8 = 0;
                      item_ptr->u32_14 = 0;
                      GT_STORE_P(item_ptr->ptr_18 , (void *) ((void *) node_ptr));
                      if (node_ptr != 0)
                      {
                        result = FUN_0036061c(node_ptr);
                        item_ptr->u32_14 = result;
                        if (0 < item_ptr->s32_18)
                        {
                          object_ptr = 0;
                          aux_ptr = cursor;
                          do
                          {
                            *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, item_ptr->voidptr_14))) + ((u32) ((__UINTPTR_TYPE__) object_ptr))))) = *aux_ptr;
                            object_ptr = ((void *) object_ptr) + 1;
                            aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) object_ptr))));
                          }
                          while (((s32) (__INTPTR_TYPE__) (((void *) ((void *) object_ptr)))) < ((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(void, item_ptr->voidptr_18)))));
                        }
                      }
                    }
                    FUN_00358078(item_ptr, &frame.slot_78);
                    if (cursor != 0)
                      goto label_2;
                    target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_ptr13, target_ptr->ptr_0);
                  }
                  else
                  {
                    target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_ptr13, target_ptr->ptr_0);
                  }
                }
              }
              else
              {
                node_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_10);
                if (((s32) (__INTPTR_TYPE__) (((void *) node_ptr))) < ((s32) (__INTPTR_TYPE__) (((void *) state_ptr))))
                {
                  object_ptr = (void *) FUN_00331da0(0x1c);
                  if (((u32) ((__UINTPTR_TYPE__) object_ptr)) != (-8))
                  {
                    item_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_10);
                    node_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_60))[2]);
                    object_ptr->s32_c = record_ptr->s32_c;
                    GT_STORE_P(object_ptr->ptr_10 , (void *) ((void *) item_ptr));
                    owner_ptr = (void *) (((LocalView_p2r9g_b12_01_00336778_tmp4 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_60) + 5)));
                    object_ptr->s8_8 = (s8) ((__INTPTR_TYPE__) node_ptr);
                    object_ptr->u32_18 = 0;
                    node_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_60))[6]);
                    object_ptr->u32_14 = 0;
                    GT_STORE_P(object_ptr->ptr_18 , (void *) ((void *) node_ptr));
                    if (node_ptr != 0)
                    {
                      result = FUN_f5f9_0036061c(GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, object_ptr->ptr_18));
                      object_ptr->u32_14 = result;
                      if (0 < object_ptr->s32_18)
                      {
                        item_ptr = 0;
                        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, owner_ptr->ptr_0);
                        while (1)
                        {
                          cursor = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + ((u32) ((__UINTPTR_TYPE__) node_ptr))));
                          aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, object_ptr->voidptr_14)))));
                          item_ptr = ((void *) item_ptr) + 1;
                          *aux_ptr = *cursor;
                          if (((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(void, object_ptr->voidptr_18)))) <= ((s32) (__INTPTR_TYPE__) (((void *) item_ptr))))
                            break;
                          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, owner_ptr->ptr_0);
                        }

                      }
                    }
                  }
                  FUN_00358078(object_ptr, &frame.slot_78);
                  object_ptr = (void *) FUN_00331da0(0x1c);
                  if (((u32) ((__UINTPTR_TYPE__) object_ptr)) != (-8))
                  {
                    word = target_ptr->u8_8;
                    state_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_c);
                    GT_STORE_P(object_ptr->ptr_10 , (void *) ((void *) GT_LOAD_P(void, target_ptr->voidptr_10)));
                    GT_STORE_P(object_ptr->ptr_c , (void *) ((void *) state_ptr));
                    object_ptr->u8_8 = word;
                    object_ptr->u32_18 = 0;
                    state_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_18);
                    object_ptr->u32_14 = 0;
                    GT_STORE_P(object_ptr->ptr_18 , (void *) ((void *) state_ptr));
                    if (0 < ((s32) ((__INTPTR_TYPE__) state_ptr)))
                    {
                      result = FUN_f5f9_0036061c(GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, object_ptr->ptr_18));
                      object_ptr->u32_14 = result;
                      if (0 < object_ptr->s32_18)
                      {
                        node_ptr = 0;
                        state_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_14);
                        while (1)
                        {
                          cursor = (void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) node_ptr + (u32) (__UINTPTR_TYPE__) state_ptr);
                          aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) node_ptr)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, object_ptr->voidptr_14)))));
                          node_ptr = ((void *) node_ptr) + 1;
                          *aux_ptr = *cursor;
                          if (((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(void, object_ptr->voidptr_18)))) <= ((s32) (__INTPTR_TYPE__) (((void *) node_ptr))))
                            break;
                          state_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_14);
                        }

                      }
                    }
                  }
                  label_1:
                  FUN_1250_00358078(object_ptr, &frame.slot_70);

                  target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_ptr13, target_ptr->ptr_0);
                }
                else
                  if (((s32) (__INTPTR_TYPE__) (((void *) node_ptr))) < ((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, target_ptr->voidptr_10))))
                {
                  if (((s32) (__INTPTR_TYPE__) (((void *) object_ptr))) < ((s32) (__INTPTR_TYPE__) (((void *) state_ptr))))
                  {
                    owner_ptr = (void *) (((LocalView_p2r9g_b12_01_00336778_tmp4 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_60) + 5)));
                    node_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_60))[6]);
                    cursor = 0;
                    if (node_ptr != 0)
                    {
                      cursor = (void *) FUN_91c7_0036061c(node_ptr);
                      item_ptr = 0;
                      do
                      {
                        temp_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) item_ptr))));
                        aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, owner_ptr->ptr_0))) + ((u32) ((__UINTPTR_TYPE__) item_ptr))));
                        item_ptr = ((void *) item_ptr) + 1;
                        *temp_ptr = *aux_ptr;
                      }
                      while (((void *) node_ptr) != item_ptr);
                    }
                    item_ptr = (void *) FUN_00331da0(0x1c);
                    if (((u32) ((__UINTPTR_TYPE__) item_ptr)) != (-8))
                    {
                      item_ptr->s32_10 = ((s32) ((__INTPTR_TYPE__) state_ptr)) + (-1);
                      GT_STORE_P(item_ptr->ptr_c , (void *) ((void *) object_ptr));
                      item_ptr->u8_8 = 0;
                      item_ptr->u32_14 = 0;
                      GT_STORE_P(item_ptr->ptr_18 , (void *) ((void *) node_ptr));
                      if (node_ptr != 0)
                      {
                        result = FUN_0036061c(node_ptr);
                        item_ptr->u32_14 = result;
                        if (0 < item_ptr->s32_18)
                        {
                          object_ptr = 0;
                          aux_ptr = cursor;
                          do
                          {
                            *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, item_ptr->voidptr_14))) + ((u32) ((__UINTPTR_TYPE__) object_ptr))))) = *aux_ptr;
                            object_ptr = ((void *) object_ptr) + 1;
                            aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) object_ptr))));
                          }
                          while (((s32) (__INTPTR_TYPE__) (((void *) ((void *) object_ptr)))) < ((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(void, item_ptr->voidptr_18)))));
                        }
                      }
                    }
                    FUN_00358078(item_ptr, &frame.slot_78);
                    if (cursor == 0)
                    {
                      node_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_10);
                    }
                    else
                    {
                      thunk_FUN_00360654(cursor);
                      node_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_10);
                    }
                  }
                  GT_STORE_P(frame.slot_48 , (void *) (((u8 *) target_ptr) + 8));
                  state_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_18);
                  cursor = 0;
                  GT_STORE_P(frame.slot_58 , (void *) GT_LOAD_P(void, target_ptr->voidptr_c));
                  walk_ptr = 0;
                  if (0 < ((s32) ((__INTPTR_TYPE__) state_ptr)))
                  {
                    walk_ptr = (void *) FUN_91c7_0036061c(state_ptr);
                    work_ptr = 0;
                    do
                    {
                      call_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) walk_ptr + (u32) (__UINTPTR_TYPE__) work_ptr));
                      scan_ptr = (u8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, target_ptr->voidptr_14))) + ((s32) ((__INTPTR_TYPE__) work_ptr))));
                      work_ptr = (GT_PTR32(u32) *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) work_ptr)) + 1));
                      *call_ptr = *scan_ptr;
                    }
                    while (state_ptr != work_ptr);
                    work_ptr = 0;
                    scan_ptr = walk_ptr;
                    do
                    {
                      call_ptr = ((s32) ((__INTPTR_TYPE__) work_ptr)) + GT_LOAD_P(void, record_ptr->voidptr_14);
                      work_ptr = (GT_PTR32(u32) *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) work_ptr)) + 1));
                      *scan_ptr = (~(*call_ptr)) & (*scan_ptr);
                      scan_ptr = scan_ptr + 1;
                    }
                    while (state_ptr != work_ptr);
                    cursor = (void *) FUN_91c7_0036061c(work_ptr);
                    work_ptr = 0;
                    do
                    {
                      scan_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) walk_ptr + (u32) (__UINTPTR_TYPE__) work_ptr));
                      call_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) cursor + (u32) (__UINTPTR_TYPE__) work_ptr));
                      work_ptr = (GT_PTR32(u32) *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) work_ptr)) + 1));
                      *call_ptr = *scan_ptr;
                    }
                    while (state_ptr != work_ptr);
                  }
                  object_ptr = (void *) FUN_00331da0(0x1c);
                  if (((u32) ((__UINTPTR_TYPE__) object_ptr)) != (-8))
                  {
                    GT_STORE_P(object_ptr->ptr_10 , (void *) ((void *) node_ptr));
                    object_ptr->u8_8 = 0;
                    GT_STORE_P(object_ptr->ptr_c , (void *) ((void *) GT_LOAD_P(GT_PTR32(u32), frame.slot_58)));
                    object_ptr->u32_14 = 0;
                    GT_STORE_P(object_ptr->ptr_18 , (void *) ((void *) state_ptr));
                    if (0 < ((s32) ((__INTPTR_TYPE__) state_ptr)))
                    {
                      result = FUN_0036061c(state_ptr);
                      object_ptr->u32_14 = result;
                      if (0 < object_ptr->s32_18)
                      {
                        node_ptr = 0;
                        aux_ptr = cursor;
                        do
                        {
                          *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, object_ptr->voidptr_14))) + ((u32) ((__UINTPTR_TYPE__) node_ptr))))) = *aux_ptr;
                          node_ptr = ((void *) node_ptr) + 1;
                          aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) node_ptr))));
                        }
                        while (((s32) (__INTPTR_TYPE__) (((void *) ((void *) node_ptr)))) < ((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(void, object_ptr->voidptr_18)))));
                      }
                    }
                  }
                  FUN_00358078(object_ptr, &frame.slot_88);
                  if (cursor != 0)
                  {
                    thunk_FUN_00360654(cursor);
                  }
                  if (walk_ptr == 0)
                  {
                    object_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_10);
                  }
                  else
                  {
                    thunk_FUN_00360654(walk_ptr);
                    object_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_10);
                  }
                  state_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_18);
                  work_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_ptr13, frame.slot_48))[2]);
                  cursor = 0;
                  if (0 < ((s32) ((__INTPTR_TYPE__) state_ptr)))
                  {
                    cursor = (void *) FUN_91c7_0036061c(state_ptr);
                    value_ptr = 0;
                    do
                    {
                      temp_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) cursor + (u32) (__UINTPTR_TYPE__) value_ptr));
                      aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, target_ptr->voidptr_14))) + ((s32) ((__INTPTR_TYPE__) value_ptr))));
                      value_ptr = (GT_PTR32(u32) *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) value_ptr)) + 1));
                      *temp_ptr = *aux_ptr;
                    }
                    while (state_ptr != value_ptr);
                  }
                  node_ptr = (void *) FUN_00331da0(0x1c);
                  if (((u32) ((__UINTPTR_TYPE__) node_ptr)) != (-8))
                  {
                    GT_STORE_P(node_ptr->ptr_10 , (void *) work_ptr);
                    GT_STORE_P(node_ptr->ptr_c , (void *) (((u8 *) object_ptr) + 1));
                    node_ptr->u8_8 = 0;
                    node_ptr->u32_14 = 0;
                    GT_STORE_P(node_ptr->ptr_18 , (void *) ((void *) state_ptr));
                    if (0 < ((s32) ((__INTPTR_TYPE__) state_ptr)))
                    {
                      result = FUN_0036061c(state_ptr);
                      node_ptr->u32_14 = result;
                      if (0 < node_ptr->s32_18)
                      {
                        object_ptr = 0;
                        aux_ptr = cursor;
                        do
                        {
                          *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) object_ptr)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, node_ptr->voidptr_14)))))) = *aux_ptr;
                          object_ptr = ((void *) object_ptr) + 1;
                          aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) object_ptr))));
                        }
                        while (((s32) (__INTPTR_TYPE__) (((void *) ((void *) object_ptr)))) < ((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(void, node_ptr->voidptr_18)))));
                      }
                    }
                  }
                  FUN_00358078(node_ptr, &frame.slot_70);
                  if (cursor == 0)
                  {
                    target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_ptr13, target_ptr->ptr_0);
                  }
                  else
                  {
                    label_2:
                    thunk_FUN_73c9_0035dfc0(cursor);

                    target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_ptr13, target_ptr->ptr_0);
                  }
                }
                else
                {
                  if (((s32) (__INTPTR_TYPE__) (((void *) object_ptr))) < ((s32) (__INTPTR_TYPE__) (((void *) state_ptr))))
                  {
                    owner_ptr = (void *) (((LocalView_p2r9g_b12_01_00336778_tmp4 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_60) + 5)));
                    node_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_60))[6]);
                    cursor = 0;
                    if (node_ptr != 0)
                    {
                      cursor = (void *) FUN_91c7_0036061c(node_ptr);
                      item_ptr = 0;
                      do
                      {
                        temp_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) item_ptr))));
                        aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, owner_ptr->ptr_0))) + ((u32) ((__UINTPTR_TYPE__) item_ptr))));
                        item_ptr = ((void *) item_ptr) + 1;
                        *temp_ptr = *aux_ptr;
                      }
                      while (((void *) node_ptr) != item_ptr);
                    }
                    item_ptr = (void *) FUN_00331da0(0x1c);
                    if (((u32) ((__UINTPTR_TYPE__) item_ptr)) != (-8))
                    {
                      item_ptr->s32_10 = ((s32) ((__INTPTR_TYPE__) state_ptr)) + (-1);
                      GT_STORE_P(item_ptr->ptr_c , (void *) ((void *) object_ptr));
                      item_ptr->u8_8 = 0;
                      item_ptr->u32_14 = 0;
                      GT_STORE_P(item_ptr->ptr_18 , (void *) ((void *) node_ptr));
                      if (node_ptr != 0)
                      {
                        result = FUN_0036061c(node_ptr);
                        item_ptr->u32_14 = result;
                        if (0 < item_ptr->s32_18)
                        {
                          object_ptr = 0;
                          aux_ptr = cursor;
                          do
                          {
                            *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) object_ptr)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, item_ptr->voidptr_14)))))) = *aux_ptr;
                            object_ptr = ((void *) object_ptr) + 1;
                            aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) object_ptr))));
                          }
                          while (((s32) (__INTPTR_TYPE__) (((void *) ((void *) object_ptr)))) < ((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(void, item_ptr->voidptr_18)))));
                        }
                      }
                    }
                    FUN_00358078(item_ptr, &frame.slot_78);
                    if (cursor == 0)
                    {
                      node_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_10);
                    }
                    else
                    {
                      thunk_FUN_00360654(cursor);
                      node_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_10);
                    }
                  }
                  state_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_10);
                  if (((s32) (__INTPTR_TYPE__) (((void *) state_ptr))) < ((s32) (__INTPTR_TYPE__) (((void *) node_ptr))))
                  {
                    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp, record_ptr->ptr_18);
                    frame.slot_54 = ((s32) ((__INTPTR_TYPE__) state_ptr)) + 1;
                    cursor = 0;
                    if (object_ptr != 0)
                    {
                      cursor = (void *) FUN_91c7_0036061c(object_ptr);
                      item_ptr = 0;
                      do
                      {
                        temp_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) item_ptr))));
                        aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) item_ptr)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, record_ptr->voidptr_14)))));
                        item_ptr = ((void *) item_ptr) + 1;
                        *temp_ptr = *aux_ptr;
                      }
                      while (((void *) object_ptr) != item_ptr);
                    }
                    item_ptr = (void *) FUN_00331da0(0x1c);
                    if (((u32) ((__UINTPTR_TYPE__) item_ptr)) != (-8))
                    {
                      GT_STORE_P(item_ptr->ptr_10 , (void *) ((void *) node_ptr));
                      item_ptr->u8_8 = 0;
                      item_ptr->s32_c = frame.slot_54;
                      item_ptr->u32_14 = 0;
                      GT_STORE_P(item_ptr->ptr_18 , (void *) ((void *) object_ptr));
                      if (object_ptr != 0)
                      {
                        result = FUN_0036061c(object_ptr);
                        item_ptr->u32_14 = result;
                        if (0 < item_ptr->s32_18)
                        {
                          object_ptr = 0;
                          aux_ptr = cursor;
                          do
                          {
                            *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) object_ptr)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, item_ptr->voidptr_14)))))) = *aux_ptr;
                            object_ptr = ((void *) object_ptr) + 1;
                            aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) object_ptr))));
                          }
                          while (((s32) (__INTPTR_TYPE__) (((void *) ((void *) object_ptr)))) < ((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(void, item_ptr->voidptr_18)))));
                        }
                      }
                    }
                    FUN_00358078(item_ptr, &frame.slot_78);
                    if (cursor == 0)
                    {
                      state_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_10);
                    }
                    else
                    {
                      thunk_FUN_00360654(cursor);
                      state_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_10);
                    }
                  }
                  work_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_18);
                  value_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_c);
                  cursor = 0;
                  walk_ptr = 0;
                  if (0 < ((s32) ((__INTPTR_TYPE__) work_ptr)))
                  {
                    walk_ptr = (void *) FUN_91c7_0036061c(work_ptr);
                    data_ptr = 0;
                    do
                    {
                      call_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) walk_ptr + (u32) (__UINTPTR_TYPE__) data_ptr));
                      scan_ptr = (u8 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) data_ptr)) + ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, target_ptr->voidptr_14)))));
                      data_ptr = (GT_PTR32(u32) *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) data_ptr)) + 1));
                      *call_ptr = *scan_ptr;
                    }
                    while (work_ptr != data_ptr);
                    data_ptr = 0;
                    scan_ptr = walk_ptr;
                    do
                    {
                      call_ptr = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, record_ptr->voidptr_14)) + (u32) (__UINTPTR_TYPE__) data_ptr));
                      data_ptr = (GT_PTR32(u32) *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) data_ptr)) + 1));
                      *scan_ptr = (~(*call_ptr)) & (*scan_ptr);
                      scan_ptr = scan_ptr + 1;
                    }
                    while (work_ptr != data_ptr);
                    cursor = (void *) FUN_91c7_0036061c(data_ptr);
                    data_ptr = 0;
                    do
                    {
                      scan_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) walk_ptr + (u32) (__UINTPTR_TYPE__) data_ptr));
                      call_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) cursor + (u32) (__UINTPTR_TYPE__) data_ptr));
                      data_ptr = (GT_PTR32(u32) *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) data_ptr)) + 1));
                      *call_ptr = *scan_ptr;
                    }
                    while (work_ptr != data_ptr);
                  }
                  object_ptr = (void *) FUN_00331da0(0x1c);
                  if (((u32) ((__UINTPTR_TYPE__) object_ptr)) != (-8))
                  {
                    GT_STORE_P(object_ptr->ptr_10 , (void *) ((void *) state_ptr));
                    GT_STORE_P(object_ptr->ptr_c , (void *) ((void *) value_ptr));
                    object_ptr->u8_8 = 0;
                    object_ptr->u32_14 = 0;
                    GT_STORE_P(object_ptr->ptr_18 , (void *) ((void *) work_ptr));
                    if (0 < ((s32) ((__INTPTR_TYPE__) work_ptr)))
                    {
                      result = FUN_0036061c(work_ptr);
                      object_ptr->u32_14 = result;
                      if (0 < object_ptr->s32_18)
                      {
                        node_ptr = 0;
                        aux_ptr = cursor;
                        do
                        {
                          *((u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) node_ptr)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, object_ptr->voidptr_14)))))) = *aux_ptr;
                          node_ptr = ((void *) node_ptr) + 1;
                          aux_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + ((u32) ((__UINTPTR_TYPE__) node_ptr))));
                        }
                        while (((s32) (__INTPTR_TYPE__) (((void *) ((void *) node_ptr)))) < ((s32) (__INTPTR_TYPE__) (((void *) GT_LOAD_P(void, object_ptr->voidptr_18)))));
                      }
                    }
                  }
                  FUN_00358078(object_ptr, &frame.slot_88);
                  if (cursor != 0)
                  {
                    thunk_FUN_00360654(cursor);
                  }
                  if (walk_ptr == 0)
                  {
                    target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_ptr13, target_ptr->ptr_0);
                  }
                  else
                  {
                    thunk_FUN_00360654(walk_ptr);
                    target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_ptr13, target_ptr->ptr_0);
                  }
                }
              }
            }
            while (((void *) (&frame.slot_80)) != ((void *) target_ptr));
          }
          FUN_0044e070(&frame.slot_80, &frame.slot_70);
          FUN_0044e288(&frame.slot_70);
          GT_STORE_P(frame.slot_60 , (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_60)->voidptr_0));
        }
        while ((&frame.slot_90) != ((void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_60)));
      }
      FUN_0044e070(&frame.slot_90, &frame.slot_78);
      if (((void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_ptr13, frame.slot_80)) != (&frame.slot_80))
      {
        FUN_00358018(&frame.slot_88, GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_ptr13, frame.slot_80), &frame.slot_80);
      }
      FUN_0044e288(&frame.slot_78);
      FUN_0044e288(&frame.slot_80);
      GT_STORE_P(frame.slot_5c , (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_5c)->voidptr_0));
    }
    while (((void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00336778_tmp4, frame.slot_5c)) != GT_LOAD_P(LocalView_p2r9g_b12_01_NestedView_00336778_1, frame.slot_40));
    FUN_0044e070(GT_LOAD_P(LocalView_p2r9g_b12_01_NestedView_00336778_1, frame.slot_40), &frame.slot_88);
    FUN_0044e288(&frame.slot_88);
  }
  FUN_0044e288(&frame.slot_90);
  return;
}
