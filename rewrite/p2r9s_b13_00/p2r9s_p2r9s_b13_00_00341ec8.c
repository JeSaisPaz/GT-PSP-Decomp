/* GT PSP EBOOT 0x00341ec8 - leaf helper */
#include "p2r9s_b13_00.h"
s32 p2r9s_p2r9s_b13_00_00341ec8(Arg0Object_f1980f *object, s16 value2, u32 value3, u32 value4, u32 value5, s8 value6)
{
  s32 *aux_ptr;
  u8 result;
  s8 state;
  s16 word;
  s16 value;
  u16 call_result;
  s16 out_value;
  LocalView_p2r9s_b13_00_00341ec8_tmp *object_ptr;
  s32 status;
  LocalView_p2r9s_b13_00_00341ec8_ptr2 *item_ptr;
  s32 *temp_ptr;
  void *cursor;
  void *scan_ptr;
  LocalView_p2r9s_b13_00_00341ec8_ptr4 *node_ptr;
  LocalView_p2r9s_b13_00_00341ec8_ptr5 *record_ptr;
  LocalView_p2r9s_b13_00_00341ec8_tmp5 *owner_ptr;
  s8 *walk_ptr;
  LocalView_p2r9s_b13_00_00341ec8_ptr7 *target_ptr;
  LocalView_p2r9s_b13_00_00341ec8_ptr8 *slot_ptr;
  void *offset_ptr;
  u8 status_value;
  void *call_ptr;
  (void) value3;
  (void) value4;
  object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00341ec8_1, GT_LOAD_P(Vtable_00341ec8_object, object->ptr_0)->ptr_90)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, value5));
  status = -1;
  if ((-1) < ((s32) ((__UINTPTR_TYPE__) object_ptr)))
  {
    item_ptr = (void *) FUN_0033abd0(((void *) object) + 0x154, (s32) value2);
    if (item_ptr == 0)
    {
      status = -1;
    }
    else
    {
      status = -1;
      if (item_ptr->s32_0 != 0)
      {
        status_value = 0;
        if (value6 != '\0')
        {
          status_value = object->u8_936 != '\0';
        }
        temp_ptr = ((void *) object) + 0x12c;
        call_result = GT_LOAD_FN(Vcall_00341ec8_1, GT_LOAD_P(Vtable_00341ec8_object, object->ptr_0)->ptr_90)(object, 0, 0, 0, 0);
        FUN_003304e0(temp_ptr);
        status = FUN_0033e204(object);
        if (status < 0)
        {
          FUN_0033057c(temp_ptr);
          status = -1;
        }
        else
        {
          slot_ptr = ((void *) object) + 0xcc;
          cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
          scan_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_00_00341ec8_tmp, item_ptr->ptr_8);
          result = item_ptr->u8_9;
          node_ptr = (void *) FUN_00328b18(slot_ptr, 0x60, 0x10);
          if (node_ptr != 0)
          {
            FUN_fd12_0033a45c(node_ptr, (s32) ((s16) status), 0, value5, cursor, scan_ptr, (s8) ((__INTPTR_TYPE__) object_ptr), result, call_result, status_value, (s32) value2, slot_ptr);
          }
          target_ptr = ((void *) object) + 0x454;
          FUN_0033a64c(node_ptr, item_ptr->s32_c, item_ptr->s32_10, item_ptr->s32_14);
          word = node_ptr->s16_0;
          value = node_ptr->s16_28;
          out_value = GT_LOAD_FN(Vcall_00341ec8_1, GT_LOAD_P(Vtable_00341ec8_object, object->ptr_0)->ptr_90)(object, 0, 0, 0, 0);
          FUN_0033ee74(object, (s32) word, (s32) value, (s32) out_value, 0, 0, gt_ptr_from_u32(value5), status_value, 0xffffffff);
          record_ptr = (void *) FUN_00328b18(slot_ptr, 0xc, 0x10);
          if (record_ptr != 0)
          {
            GT_STORE_P(record_ptr->ptr_0 , (void *) node_ptr);
            record_ptr->u32_4 = 0;
            record_ptr->u32_8 = 0;
          }
          cursor = (void *) GT_LOAD_P(void, object->voidptr_8d4);
          object_ptr = (LocalView_p2r9s_b13_00_00341ec8_tmp *) ((__INTPTR_TYPE__) (-1));
          if (cursor != 0)
          {
            object_ptr = 0;
            item_ptr = (void *) target_ptr;
            slot_ptr = (void *) target_ptr;
            do
            {
              aux_ptr = ((void *) item_ptr) + 0x400;
              item_ptr = (LocalView_p2r9s_b13_00_00341ec8_ptr2 *) (((u8 *) item_ptr) + 1);
              if ((((s8) (*aux_ptr)) != '\0') && (status == slot_ptr->s32_200))
              {
                if (((-1) < ((s32) ((__UINTPTR_TYPE__) object_ptr))) && (((u32 *) target_ptr)[(__UINTPTR_TYPE__) object_ptr] != 0))
                  goto label_1;
                break;
              }
              object_ptr = ((void *) object_ptr) + 1;
              slot_ptr = (LocalView_p2r9s_b13_00_00341ec8_ptr8 *) (((u8 *) slot_ptr) + 4);
            }
            while (cursor != object_ptr);
            object_ptr = 0;
            if (cursor == 0)
            {
              label_2:
              object_ptr = (LocalView_p2r9s_b13_00_00341ec8_tmp *) ((__INTPTR_TYPE__) (-1));

            }
            else
            {
              state = (s8) object->u8_854;
              item_ptr = (void *) target_ptr;
              while (state != '\0')
              {
                object_ptr = (LocalView_p2r9s_b13_00_00341ec8_tmp *) (((u8 *) object_ptr) + 1);
                if (object_ptr == cursor)
                  goto label_2;
                walk_ptr = (void *) (((u8 *) item_ptr) + 0x401);
                item_ptr = (LocalView_p2r9s_b13_00_00341ec8_ptr2 *) (((u8 *) item_ptr) + 1);
                state = *walk_ptr;
              }

              *((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) target_ptr))) + 0x400) = 1;
            }
          }
          cursor = (void *) GT_LOAD_P(void, object->voidptr_8d8);
          ((u32 *) target_ptr)[((s32) ((__INTPTR_TYPE__) object_ptr)) + 0x80] = status;
          GT_STORE_P(object->ptr_8d8 , (void *) (cursor + 1));
          GT_STORE_P(((GT_PTR32(void) *) target_ptr)[(__UINTPTR_TYPE__) object_ptr], (void *) ((void *) record_ptr));
          record_ptr->u32_4 = 0;
          if ((object_ptr != 0) && ((cursor = (LocalView_p2r9s_b13_00_00341ec8_tmp *) (((u8 *) object_ptr) + (-1)), (-1) < ((s32) ((__UINTPTR_TYPE__) cursor)))))
          {
            item_ptr = (LocalView_p2r9s_b13_00_00341ec8_ptr2 *) (((u8 *) target_ptr) + (((s32) ((__INTPTR_TYPE__) cursor)) * 4));
            walk_ptr = (void *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) target_ptr))) + 0x3ff);
            scan_ptr = 0;
            do
            {
              call_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) cursor) - ((u8 *) scan_ptr)));
              scan_ptr = scan_ptr + 1;
              if (((((s32) (__INTPTR_TYPE__) (call_ptr)) < ((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, object->voidptr_8d4)))) && ((*walk_ptr) != '\0')) && ((owner_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0), owner_ptr != 0)))
              {
                GT_STORE_P(owner_ptr->ptr_8 , (void *) record_ptr);
                GT_STORE_P(record_ptr->ptr_4 , (void *) ((void *) owner_ptr));
                break;
              }
              item_ptr = (LocalView_p2r9s_b13_00_00341ec8_ptr2 *) (((u8 *) item_ptr) + (-4));
              walk_ptr = (void *) (((u8 *) walk_ptr) + (-1));
            }
            while (object_ptr != scan_ptr);
          }
          offset_ptr = (LocalView_p2r9s_b13_00_00341ec8_tmp *) (((u8 *) object_ptr) + 1);
          record_ptr->u32_8 = 0;
          if (((u32) ((__UINTPTR_TYPE__) offset_ptr)) < 0x80)
          {
            walk_ptr = (void *) (((u8 *) (((s32) ((__INTPTR_TYPE__) target_ptr)) + object_ptr)) + 0x401);
            target_ptr = (LocalView_p2r9s_b13_00_00341ec8_ptr7 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) target_ptr) + (u32) (__UINTPTR_TYPE__) offset_ptr)));
            do
            {
              if (((((s32) ((__INTPTR_TYPE__) offset_ptr)) < object->s32_8d4) && ((-1) < ((s32) ((__INTPTR_TYPE__) offset_ptr)))) && (((*walk_ptr) != '\0') && ((object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_00_00341ec8_tmp, target_ptr->ptr_0), object_ptr != 0))))
              {
                GT_STORE_P(object_ptr->ptr_4 , (void *) record_ptr);
                GT_STORE_P(record_ptr->ptr_8 , (void *) ((void *) object_ptr));
                break;
              }
              offset_ptr = offset_ptr + 1;
              target_ptr = target_ptr + 1;
              walk_ptr = walk_ptr + 1;
            }
            while (offset_ptr != ((void *) ((__INTPTR_TYPE__) 0x80)));
          }
          label_1:
          FUN_73c9_0033057c(temp_ptr);

        }
      }
    }
  }
  return status;
}
