/* GT PSP EBOOT 0x0033daf4 - leaf helper */
#include "p2r9g_b12_01.h"
u32 p2r9g_p2r9g_b12_01_0033daf4(Arg0Object_3f1f81 *value, s32 value2)
{
  LocalView_p2r9g_b12_01_0033daf4_tmp *object_ptr;
  LocalView_p2r9g_b12_01_0033daf4_tmp2 *item_ptr;
  s8 *cursor;
  LocalView_p2r9g_b12_01_0033daf4_tmp3 *node_ptr;
  LocalView_p2r9g_b12_01_0033daf4_tmp4 *record_ptr;
  LocalView_p2r9g_b12_01_0033daf4_ptr2 *owner_ptr;
  s32 offset;
  LocalView_p2r9g_b12_01_0033daf4_ptr3 *target_ptr;
  u32 delta;
  LocalView_p2r9g_b12_01_0033daf4_ptr4 *slot_ptr;
  LocalView_p2r9g_b12_01_0033daf4_ptr5 *entry_ptr;
  void *scan_ptr;
  void *aux_ptr;
  aux_ptr = ((void *) value) + 0x12c;
  FUN_003304e0(aux_ptr);
  scan_ptr = ((void *) value) + 0x454;
  if (value2 == (-1))
  {
    if (value->s32_8d4 == 0)
    {
      owner_ptr = 0;
    }
    else
    {
      node_ptr = 0;
      item_ptr = scan_ptr;
      if (value->u8_854 == '\0')
      {
        do
        {
          node_ptr = ((void *) node_ptr) + 1;
          if (GT_LOAD_P(void, value->voidptr_8d4) == node_ptr)
          {
            owner_ptr = 0;
            goto label_1;
          }
          cursor = ((void *) item_ptr) + 0x401;
          item_ptr = ((void *) item_ptr) + 1;
        }
        while ((*cursor) == '\0');
        if (((s32) ((__UINTPTR_TYPE__) node_ptr)) < 0)
        {
          owner_ptr = 0;
          goto label_1;
        }
      }
      else
      {
        node_ptr = 0;
      }
      owner_ptr = (void *) (GT_LOAD_P(u32, *((GT_PTR32(u32) *) gt_ptr_from_u32(gt_u32_from_ptr((u8 *) scan_ptr) + (u32) (((s32) ((__INTPTR_TYPE__) node_ptr)) * 4)))));
    }
  }
  else
  {
    owner_ptr = 0;
    if (GT_LOAD_P(void, value->voidptr_8d4) != 0)
    {
      item_ptr = scan_ptr;
      node_ptr = scan_ptr;
      do
      {
        cursor = ((void *) item_ptr) + 0x400;
        item_ptr = (LocalView_p2r9g_b12_01_0033daf4_tmp2 *) (((u8 *) item_ptr) + 1);
        if (((*cursor) != '\0') && (value2 == node_ptr->s32_200))
        {
          if (((s32) ((__INTPTR_TYPE__) owner_ptr)) < 0)
          {
            owner_ptr = 0;
          }
          else
          {
            owner_ptr = (void *) (GT_LOAD_P(u32, *((GT_PTR32(u32) *) gt_ptr_from_u32(gt_u32_from_ptr((u8 *) scan_ptr) + (u32) (((s32) ((__INTPTR_TYPE__) owner_ptr)) * 4)))));
          }
          goto label_1;
        }
        owner_ptr = (LocalView_p2r9g_b12_01_0033daf4_ptr2 *) (((u8 *) owner_ptr) + 1);
        node_ptr = (LocalView_p2r9g_b12_01_0033daf4_tmp3 *) (((u8 *) node_ptr) + 4);
      }
      while (GT_LOAD_P(void, value->voidptr_8d4) != owner_ptr);
      owner_ptr = 0;
    }
  }
  label_1:
  if (owner_ptr != 0)
  {
    entry_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033daf4_ptr5, owner_ptr->ptr_0);
    if (entry_ptr != 0)
    {
      label_2:
      if (entry_ptr->s16_28 < 0)
      {
        item_ptr = (void *) GT_LOAD_P(void, value->voidptr_8d4);
      }
      else
      {
        item_ptr = (void *) FUN_0033abd0((Arg0Object_3f1f81 *) (((u8 *) value) + 0x154), (s32) entry_ptr->s16_28);
        if (item_ptr != 0)
        {
          if (item_ptr->s32_10 == 0)
          {
            item_ptr = (void *) GT_LOAD_P(void, value->voidptr_8d4);
            goto label_3;
          }
          FUN_0033ad24(item_ptr, (s32) entry_ptr->s16_16, (s32) entry_ptr->s16_0);
        }
        item_ptr = (void *) GT_LOAD_P(void, value->voidptr_8d4);
      }

      label_3:
      if (item_ptr != 0)
      {
        offset = 0;
        node_ptr = scan_ptr;
        record_ptr = scan_ptr;
        do
        {
          cursor = (void *) (((u8 *) node_ptr) + 0x400);
          node_ptr = (LocalView_p2r9g_b12_01_0033daf4_tmp3 *) (((u8 *) node_ptr) + 1);
          if (((*cursor) != '\0') && (((s32) entry_ptr->s16_0) == record_ptr->s32_200))
          {
            if ((-1) < offset)
            {
              node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033daf4_tmp3, value->ptr_8d8);
              record_ptr = (LocalView_p2r9g_b12_01_0033daf4_tmp4 *) ((__INTPTR_TYPE__) (offset + (-1)));
              *((u32 *) (((u8 *) scan_ptr) + (offset * 4))) = 0;
              *((((u8 *) scan_ptr) + offset) + 0x400) = 0;
              GT_STORE_P(value->ptr_8d8 , (LocalView_p2r9g_b12_01_0033daf4_tmp3 *) (((u8 *) node_ptr) + (-1)));
              if (((s32) ((__UINTPTR_TYPE__) record_ptr)) < 0)
                goto label_4;
              target_ptr = (void *) (((u8 *) scan_ptr) + (((s32) ((__INTPTR_TYPE__) record_ptr)) * 4));
              cursor = (scan_ptr + offset) + 0x3ff;
              node_ptr = 0;
              goto label_5;
            }
            break;
          }
          offset = offset + 1;
          record_ptr = ((void *) record_ptr) + 4;
        }
        while (((u32) ((__UINTPTR_TYPE__) item_ptr)) != ((u32) offset));
      }

      goto label_6;
    }
  }

  FUN_0033057c(aux_ptr);
  return 0;
  while (1)
  {
    target_ptr = target_ptr + (-1);
    cursor = cursor + (-1);
    if (((u32) offset) == ((u32) ((__UINTPTR_TYPE__) node_ptr)))
      break;
    label_5:
    object_ptr = (LocalView_p2r9g_b12_01_0033daf4_tmp *) ((__INTPTR_TYPE__) (((u8 *) record_ptr) - ((u8 *) node_ptr)));

    node_ptr = ((void *) node_ptr) + 1;
    if (((((s32) (__INTPTR_TYPE__) ((void *) object_ptr)) < ((s32) (__INTPTR_TYPE__) ((void *) item_ptr))) && ((*cursor) != '\0')) && ((object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033daf4_tmp3, target_ptr->ptr_0), object_ptr != 0)))
    {
      delta = offset + 1;
      if (0x7f < delta)
      {
        object_ptr->u32_8 = 0;
        goto label_6;
      }
      target_ptr = scan_ptr + (delta * 4);
      cursor = (scan_ptr + offset) + 0x401;
      goto label_7;
    }
  }

  label_4:
  delta = offset + 1;

  if (delta < 0x80)
  {
    target_ptr = scan_ptr + (delta * 4);
    cursor = (scan_ptr + offset) + 0x401;
    do
    {
      if (((((u32) ((s32) delta)) < ((u32) ((__UINTPTR_TYPE__) item_ptr))) && ((-1) < ((s32) delta))) && (((*cursor) != '\0') && (GT_LOAD_P(LocalView_p2r9g_b12_01_0033daf4_tmp3, target_ptr->ptr_0) != 0)))
      {
        GT_LOAD_P(LocalView_p2r9g_b12_01_0033daf4_tmp3, target_ptr->ptr_0)->u32_4 = 0;
        break;
      }
      delta = delta + 1;
      target_ptr = target_ptr + 1;
      cursor = cursor + 1;
    }
    while (delta != 0x80);
  }
  label_6:
  FUN_0033a5f8(entry_ptr);

  FUN_6c6e_00328e7c(((Arg0Object_3f1f81 *) ((void *) value + 0xcc)), entry_ptr);
  if (value2 != (-1))
  {
    label_8:
    FUN_73c9_0033057c(aux_ptr);

    return 1;
  }
  slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033daf4_ptr4, owner_ptr->ptr_8);
  FUN_6c6e_00328e7c(((Arg0Object_3f1f81 *) ((void *) value + 0xcc)), owner_ptr);
  if ((slot_ptr == 0) || ((entry_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033daf4_ptr5, slot_ptr->ptr_0), entry_ptr == 0)))
    goto label_8;
  owner_ptr = (void *) slot_ptr;
  goto label_2;
  while (1)
  {
    delta = delta + 1;
    target_ptr = target_ptr + 1;
    cursor = cursor + 1;
    if (delta == 0x80)
      break;
    label_7:
    if (((((u32) ((s32) delta)) < ((u32) ((__UINTPTR_TYPE__) item_ptr))) && ((-1) < ((s32) delta))) && (((*cursor) != '\0') && ((node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033daf4_tmp3, target_ptr->ptr_0), node_ptr != 0))))
    {
      GT_STORE_P(node_ptr->ptr_4 , (void *) object_ptr);
      GT_STORE_P(object_ptr->ptr_8 , (void *) ((void *) node_ptr));
      goto label_6;
    }

  }

  object_ptr->u32_8 = 0;
  goto label_6;
}
