/* GT PSP EBOOT 0x003412ec - leaf helper */
#include "p2r9s_b13_00.h"
void p2r9s_p2r9s_b13_00_003412ec(Arg0Object_fee640 *value, u32 value2, u32 value3, Arg3Object_98c52e *value4, u32 value5)
{
  Frame_003412ec frame;
  u8 result;
  u8 state;
  s16 status;
  LocalView_p2r9s_b13_00_003412ec_ptr *object_ptr;
  LocalView_p2r9s_b13_00_003412ec_ptr2 *item_ptr;
  LocalView_p2r9s_b13_00_003412ec_ptr3 *node_ptr;
  LocalView_p2r9s_b13_00_003412ec_ptr4 *record_ptr;
  void *cursor;
  u32 word;
  s8 *scan_ptr;
  void *walk_ptr;
  LocalView_p2r9s_b13_00_003412ec_tmp4 *owner_ptr;
  LocalView_p2r9s_b13_00_003412ec_tmp5 *target_ptr;
  LocalView_p2r9s_b13_00_003412ec_ptr6 *slot_ptr;
  void *offset_ptr;
  LocalView_p2r9s_b13_00_003412ec_tmp7 *entry_ptr;
  (void) value2;
  (void) value3;
  if (((0x17 < value5) && ((object_ptr = (void *) FUN_0033abd0(((void *) value) + 0x154, (s32) value4->s16_a), object_ptr != 0))) && ((entry_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_00_003412ec_tmp7, object_ptr->ptr_0), entry_ptr != 0)))
  {
    offset_ptr = ((void *) value) + 0x454;
    if (value->s32_8d4 == 0)
    {
      label_1:
      state = value4->u8_e;

    }
    else
    {
      owner_ptr = 0;
      cursor = offset_ptr;
      target_ptr = offset_ptr;
      do
      {
        scan_ptr = (void *) (((u8 *) cursor) + 0x400);
        cursor = ((u8 *) cursor) + 1;
        if (((*scan_ptr) != '\0') && (((s32) value4->s16_8) == target_ptr->s32_200))
        {
          if (((s32) ((__UINTPTR_TYPE__) owner_ptr)) < 0)
          {
            state = value4->u8_e;
            goto label_2;
          }
          if ((*((s32 *) (((u8 *) offset_ptr) + (((s32) ((__INTPTR_TYPE__) owner_ptr)) * 4)))) != 0)
          {
            return;
          }
          goto label_1;
        }
        owner_ptr = ((void *) owner_ptr) + 1;
        target_ptr = ((void *) target_ptr) + 4;
      }
      while (GT_LOAD_P(void, value->voidptr_8d4) != owner_ptr);
      state = value4->u8_e;
    }
    label_2:
    if (state == '\0')
    {
      GT_STORE_P(frame.slot_40 , 0);
    }
    else
    {
      GT_STORE_P(frame.slot_40 , (void *) (((void *) value4) + 0x18));
      if (value5 < ((u32) ((__UINTPTR_TYPE__) (((void *) entry_ptr) + 0x18))))
      {
        GT_STORE_P(frame.slot_40 , 0);
      }
    }

    target_ptr = (LocalView_p2r9s_b13_00_003412ec_tmp5 *) (((u8 *) value) + 0xcc);
    owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_00_003412ec_tmp4, object_ptr->ptr_4);
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
    result = object_ptr->u8_9;
    item_ptr = (void *) FUN_00328b18(target_ptr, 0x60, 0x10);
    if (item_ptr != 0)
    {
      FUN_0033a45c(item_ptr, (s32) value4->s16_8, 0, GT_LOAD_P(void, frame.slot_40), entry_ptr, owner_ptr, (s8) ((__INTPTR_TYPE__) cursor), result, value4->u16_c, value4->u8_f, (s32) value4->s16_a, target_ptr);
    }
    word = value4->u32_14;
    item_ptr->u32_18 = value4->u32_10;
    item_ptr->u32_1c = word;
    FUN_0033a64c(item_ptr, object_ptr->s32_c, object_ptr->s32_10, object_ptr->s32_14);
    status = item_ptr->s16_0;
    node_ptr = (void *) FUN_00328b18(target_ptr, 0xc, 0x10);
    if (node_ptr != 0)
    {
      GT_STORE_P(node_ptr->ptr_0 , (void *) item_ptr);
      node_ptr->u32_4 = 0;
      node_ptr->u32_8 = 0;
    }
    cursor = (void *) GT_LOAD_P(void, value->voidptr_8d4);
    entry_ptr = (LocalView_p2r9s_b13_00_003412ec_tmp7 *) ((__INTPTR_TYPE__) (-1));
    if (cursor != 0)
    {
      owner_ptr = 0;
      entry_ptr = offset_ptr;
      target_ptr = offset_ptr;
      do
      {
        scan_ptr = (void *) (((u8 *) entry_ptr) + 0x400);
        entry_ptr = (LocalView_p2r9s_b13_00_003412ec_tmp7 *) (((u8 *) entry_ptr) + 1);
        if (((*scan_ptr) != '\0') && (((s32) status) == target_ptr->s32_200))
        {
          if (((-1) < ((s32) ((__UINTPTR_TYPE__) owner_ptr))) && ((*((s32 *) (((u8 *) offset_ptr) + (((s32) ((__INTPTR_TYPE__) owner_ptr)) * 4)))) != 0))
          {
            status = item_ptr->s16_28;
            goto label_3;
          }
          break;
        }
        owner_ptr = (LocalView_p2r9s_b13_00_003412ec_tmp4 *) (((u8 *) owner_ptr) + 1);
        target_ptr = (LocalView_p2r9s_b13_00_003412ec_tmp5 *) (((u8 *) target_ptr) + 4);
      }
      while (cursor != owner_ptr);
      entry_ptr = 0;
      if (cursor == 0)
      {
        label_4:
        entry_ptr = (LocalView_p2r9s_b13_00_003412ec_tmp7 *) ((__INTPTR_TYPE__) (-1));

      }
      else
      {
        state = value->s8_854;
        target_ptr = offset_ptr;
        while (state != '\0')
        {
          entry_ptr = (LocalView_p2r9s_b13_00_003412ec_tmp7 *) (((u8 *) entry_ptr) + 1);
          if (cursor == entry_ptr)
            goto label_4;
          scan_ptr = (void *) (((u8 *) target_ptr) + 0x401);
          target_ptr = (LocalView_p2r9s_b13_00_003412ec_tmp5 *) (((u8 *) target_ptr) + 1);
          state = *scan_ptr;
        }

        *((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) entry_ptr) + (u32) (__UINTPTR_TYPE__) offset_ptr))) + 0x400) = 1;
      }
    }
    cursor = (void *) GT_LOAD_P(u8, value->ptr_8d8);
    record_ptr = (((s32) ((__INTPTR_TYPE__) entry_ptr)) * 4) + offset_ptr;
    record_ptr->u32_200 = (s32) status;
    GT_STORE_P(value->ptr_8d8 , (void *) (cursor + 1));
    GT_STORE_P(record_ptr->ptr_0 , (void *) node_ptr);
    node_ptr->u32_4 = 0;
    if (entry_ptr != 0)
    {
      cursor = (void *) (((u8 *) entry_ptr) + (-1));
      if ((-1) < ((s32) ((__UINTPTR_TYPE__) cursor)))
      {
        slot_ptr = offset_ptr + (((s32) ((__INTPTR_TYPE__) cursor)) * 4);
        scan_ptr = (void *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) offset_ptr) + (u32) (__UINTPTR_TYPE__) entry_ptr))) + 0x3ff);
        target_ptr = 0;
        do
        {
          owner_ptr = (LocalView_p2r9s_b13_00_003412ec_tmp4 *) ((__INTPTR_TYPE__) (((u8 *) cursor) - ((u8 *) target_ptr)));
          target_ptr = ((void *) target_ptr) + 1;
          if (((((s32) (__INTPTR_TYPE__) (((void *) owner_ptr))) < ((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, value->voidptr_8d4)))) && ((*scan_ptr) != '\0')) && ((owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_00_003412ec_tmp7, slot_ptr->ptr_0), owner_ptr != 0)))
          {
            GT_STORE_P(owner_ptr->ptr_8 , (void *) node_ptr);
            GT_STORE_P(node_ptr->ptr_4 , (void *) ((void *) owner_ptr));
            break;
          }
          slot_ptr = slot_ptr + (-1);
          scan_ptr = scan_ptr + (-1);
        }
        while (((void *) entry_ptr) != target_ptr);
      }
    }
    walk_ptr = (void *) (((u8 *) entry_ptr) + 1);
    node_ptr->u32_8 = 0;
    if (((u32) ((__UINTPTR_TYPE__) walk_ptr)) < 0x80)
    {
      scan_ptr = (void *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) offset_ptr) + (u32) (__UINTPTR_TYPE__) entry_ptr))) + 0x401);
      slot_ptr = offset_ptr + (((s32) ((__INTPTR_TYPE__) walk_ptr)) * 4);
      do
      {
        if (((((s32) ((__INTPTR_TYPE__) walk_ptr)) < value->s32_8d4) && ((-1) < ((s32) ((__INTPTR_TYPE__) walk_ptr)))) && (((*scan_ptr) != '\0') && ((entry_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_00_003412ec_tmp7, slot_ptr->ptr_0), entry_ptr != 0))))
        {
          GT_STORE_P(entry_ptr->ptr_4 , (void *) node_ptr);
          GT_STORE_P(node_ptr->ptr_8 , (void *) ((void *) entry_ptr));
          break;
        }
        walk_ptr = walk_ptr + 1;
        slot_ptr = slot_ptr + 1;
        scan_ptr = scan_ptr + 1;
      }
      while (walk_ptr != ((void *) ((__INTPTR_TYPE__) 0x80)));
    }
    status = item_ptr->s16_28;
    label_3:
    if (((-1) < status) && (object_ptr->s32_c != 0))
    {
      FUN_0033ad00(object_ptr, (s32) value4->u16_c, (s32) item_ptr->s16_0);
    }

    entry_ptr = (void *) FUN_0033b098(((Arg0Object_fee640 *) ((void *) value + 0x8dc)), 0, *((s16 *) (((u8 *) item_ptr) + 0x16)), *((s16 *) (((u8 *) item_ptr) + 0x16)) >> 15);
    if ((entry_ptr != 0) && (entry_ptr->s8_5 == '\0'))
    {
      entry_ptr->u8_5 = 1;
    }
  }
  return;
}
