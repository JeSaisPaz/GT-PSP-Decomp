/* GT PSP EBOOT 0x0033f014 - leaf helper */
#include "p2r9g_b12_01.h"
s32 p2r9g_p2r9g_b12_01_0033f014(Arg0Object_1788cb *object, u32 value2, u32 value3, u32 value4, u8 value5, u8 value6, u32 value7, s8 value8)
{
  s32 *aux_ptr;
  s8 state;
  s16 word;
  s16 value;
  u16 result;
  s16 call_result;
  LocalView_p2r9g_b12_01_0033f014_tmp *object_ptr;
  s32 status;
  s32 *temp_ptr;
  LocalView_p2r9g_b12_01_0033f014_ptr3 *item_ptr;
  LocalView_p2r9g_b12_01_0033f014_ptr4 *node_ptr;
  LocalView_p2r9g_b12_01_0033f014_tmp3 *record_ptr;
  LocalView_p2r9g_b12_01_0033f014_ptr5 *owner_ptr;
  s8 *cursor;
  LocalView_p2r9g_b12_01_0033f014_ptr7 *target_ptr;
  LocalView_p2r9g_b12_01_0033f014_ptr8 *slot_ptr;
  void *scan_ptr;
  void *walk_ptr;
  void *offset_ptr;
  u8 out_value;
  void *call_ptr;
  object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0033f014_1, GT_LOAD_P(Vtable_0033f014_object, object->ptr_0)->ptr_90)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, value5));
  status = -1;
  if ((-1) < ((s32) ((__UINTPTR_TYPE__) object_ptr)))
  {
    out_value = 0;
    if (value8 != '\0')
    {
      out_value = object->u8_936 != '\0';
    }
    temp_ptr = ((void *) object) + 0x12c;
    result = GT_LOAD_FN(Vcall_0033f014_1, GT_LOAD_P(Vtable_0033f014_object, object->ptr_0)->ptr_90)(object, 0, 0, 0, 0);
    FUN_003304e0(temp_ptr);
    status = FUN_0033e204(object);
    if (status < 0)
    {
      FUN_0033057c(temp_ptr);
      status = -1;
    }
    else
    {
      owner_ptr = ((void *) object) + 0xcc;
      item_ptr = (void *) FUN_c9b8_00328b18(owner_ptr, 0x60, 0x10);
      if (item_ptr != 0)
      {
        FUN_0033a45c(item_ptr, (s32) ((s16) status), value2, value7, value3, value4, value5, value6, result, out_value, 0xffffffff, owner_ptr);
      }
      word = item_ptr->s16_0;
      value = item_ptr->s16_28;
      target_ptr = ((void *) object) + 0x454;
      call_result = GT_LOAD_FN(Vcall_0033f014_1, GT_LOAD_P(Vtable_0033f014_object, object->ptr_0)->ptr_90)(object, 0, 0, 0, 0);
      FUN_0033ee74(object, (s32) word, (s32) value, (s32) call_result, 0, 0, gt_ptr_from_u32(value7), out_value, 0xffffffff);
      node_ptr = (void *) FUN_c9b8_00328b18(owner_ptr, 0xc, 0x10);
      if (node_ptr != 0)
      {
        GT_STORE_P(node_ptr->ptr_0 , (void *) item_ptr);
        node_ptr->u32_4 = 0;
        node_ptr->u32_8 = 0;
      }
      offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_8d4);
      object_ptr = (LocalView_p2r9g_b12_01_0033f014_tmp *) ((__INTPTR_TYPE__) (-1));
      if (offset_ptr != 0)
      {
        object_ptr = 0;
        owner_ptr = (void *) target_ptr;
        slot_ptr = (void *) target_ptr;
        do
        {
          aux_ptr = ((void *) owner_ptr) + 0x400;
          owner_ptr = (LocalView_p2r9g_b12_01_0033f014_ptr5 *) (((u8 *) owner_ptr) + 1);
          if ((((s8) (*aux_ptr)) != '\0') && (status == slot_ptr->s32_200))
          {
            if (((-1) < ((s32) ((__UINTPTR_TYPE__) object_ptr))) && (((u32 *) target_ptr)[(__UINTPTR_TYPE__) object_ptr] != 0))
              goto label_1;
            break;
          }
          object_ptr = ((void *) object_ptr) + 1;
          slot_ptr = ((void *) slot_ptr) + 4;
        }
        while (offset_ptr != object_ptr);
        object_ptr = 0;
        if (offset_ptr == 0)
        {
          label_2:
          object_ptr = (LocalView_p2r9g_b12_01_0033f014_tmp *) ((__INTPTR_TYPE__) (-1));

        }
        else
        {
          state = (s8) object->u8_854;
          owner_ptr = (void *) target_ptr;
          while (state != '\0')
          {
            object_ptr = (LocalView_p2r9g_b12_01_0033f014_tmp *) (((u8 *) object_ptr) + 1);
            if (object_ptr == offset_ptr)
              goto label_2;
            cursor = (void *) (((u8 *) owner_ptr) + 0x401);
            owner_ptr = (LocalView_p2r9g_b12_01_0033f014_ptr5 *) (((u8 *) owner_ptr) + 1);
            state = *cursor;
          }

          *((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) target_ptr))) + 0x400) = 1;
        }
      }
      offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_8d8);
      ((s32 *) target_ptr)[(__UINTPTR_TYPE__) object_ptr + 0x80] = status;
      GT_STORE_P(object->ptr_8d8 , (void *) (offset_ptr + 1));
      GT_STORE_P(((GT_PTR32(void) *) target_ptr)[(__UINTPTR_TYPE__) object_ptr], (void *) ((void *) node_ptr));
      node_ptr->u32_4 = 0;
      if ((object_ptr != 0) && ((offset_ptr = (LocalView_p2r9g_b12_01_0033f014_tmp *) (((u8 *) object_ptr) + (-1)), (-1) < ((s32) ((__UINTPTR_TYPE__) offset_ptr)))))
      {
        owner_ptr = (LocalView_p2r9g_b12_01_0033f014_ptr5 *) (((u8 *) target_ptr) + (((s32) ((__INTPTR_TYPE__) offset_ptr)) * 4));
        cursor = (void *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) target_ptr))) + 0x3ff);
        scan_ptr = 0;
        do
        {
          call_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) offset_ptr) - ((u8 *) scan_ptr)));
          scan_ptr = scan_ptr + 1;
          if (((((s32) (__INTPTR_TYPE__) (call_ptr)) < ((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, object->voidptr_8d4)))) && ((*cursor) != '\0')) && ((record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033f014_tmp3, owner_ptr->ptr_0), record_ptr != 0)))
          {
            GT_STORE_P(record_ptr->ptr_8 , (void *) node_ptr);
            GT_STORE_P(node_ptr->ptr_4 , (void *) ((void *) record_ptr));
            break;
          }
          owner_ptr = (LocalView_p2r9g_b12_01_0033f014_ptr5 *) (((u8 *) owner_ptr) + (-4));
          cursor = (void *) (((u8 *) cursor) + (-1));
        }
        while (object_ptr != scan_ptr);
      }
      walk_ptr = (LocalView_p2r9g_b12_01_0033f014_tmp *) (((u8 *) object_ptr) + 1);
      node_ptr->u32_8 = 0;
      if (((u32) ((__UINTPTR_TYPE__) walk_ptr)) < 0x80)
      {
        cursor = (void *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) target_ptr))) + 0x401);
        target_ptr = (LocalView_p2r9g_b12_01_0033f014_ptr7 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) target_ptr) + (u32) (__UINTPTR_TYPE__) walk_ptr)));
        do
        {
          if (((((s32) ((__INTPTR_TYPE__) walk_ptr)) < object->s32_8d4) && ((-1) < ((s32) ((__INTPTR_TYPE__) walk_ptr)))) && (((*cursor) != '\0') && ((object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033f014_tmp, target_ptr->ptr_0), object_ptr != 0))))
          {
            GT_STORE_P(object_ptr->ptr_4 , (void *) node_ptr);
            GT_STORE_P(node_ptr->ptr_8 , (void *) ((void *) object_ptr));
            break;
          }
          walk_ptr = walk_ptr + 1;
          target_ptr = target_ptr + 1;
          cursor = cursor + 1;
        }
        while (walk_ptr != ((void *) ((__INTPTR_TYPE__) 0x80)));
      }
      label_1:
      FUN_73c9_0033057c(temp_ptr);

    }
  }
  return status;
}
