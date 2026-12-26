/* GT PSP EBOOT 0x0033ae94 - leaf helper */
#include "p2r9g_b12_01.h"
void p2r9g_p2r9g_b12_01_0033ae94(Arg0Object_d65641 *value, u16 *object2)
{
  u8 state;
  u16 word;
  LocalView_p2r9g_b12_01_0033ae94_ptr *object_ptr;
  LocalView_p2r9g_b12_01_0033ae94_ptr2 *item_ptr;
  s8 *cursor;
  LocalView_p2r9g_b12_01_0033ae94_tmp *node_ptr;
  LocalView_p2r9g_b12_01_0033ae94_tmp2 *record_ptr;
  LocalView_p2r9g_b12_01_0033ae94_ptr4 *owner_ptr;
  void *scan_ptr;
  s32 offset;
  LocalView_p2r9g_b12_01_0033ae94_tmp5 *target_ptr;
  void *aux_ptr;
  u8 *value_bytes = (u8 *) value;
  word = *object2;
  object_ptr = (void *) FUN_00328b18(value->u32_2c, 0xc, 0x10);
  if (object_ptr != 0)
  {
    GT_STORE_P(object_ptr->ptr_0 , (void *) object2);
    object_ptr->u32_4 = 0;
    object_ptr->u32_8 = 0;
  }
  aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_24);
  target_ptr = (LocalView_p2r9g_b12_01_0033ae94_tmp5 *) ((__INTPTR_TYPE__) (-1));
  if (aux_ptr != 0)
  {
    record_ptr = 0;
    target_ptr = (void *) value;
    node_ptr = (void *) value;
    do
    {
      cursor = ((void *) target_ptr) + 0x20;
      target_ptr = ((void *) target_ptr) + 1;
      if (((*cursor) != '\0') && (((u32) word) == node_ptr->u32_10))
      {
        if (((-1) < ((s32) ((__UINTPTR_TYPE__) record_ptr))) && ((*((s32 *) (((void *) value) + (((s32) ((__INTPTR_TYPE__) record_ptr)) * 4)))) != 0))
        {
          return;
        }
        break;
      }
      record_ptr = ((void *) record_ptr) + 1;
      node_ptr = ((void *) node_ptr) + 4;
    }
    while (aux_ptr != record_ptr);
    target_ptr = 0;
    if (aux_ptr == 0)
    {
      label_1:
      target_ptr = (LocalView_p2r9g_b12_01_0033ae94_tmp5 *) ((__INTPTR_TYPE__) (-1));

    }
    else
    {
      state = value->u8_20;
      node_ptr = (void *) value;
      while (state != '\0')
      {
        target_ptr = ((void *) target_ptr) + 1;
        if (target_ptr == aux_ptr)
          goto label_1;
        cursor = (void *) (((u8 *) node_ptr) + 0x21);
        node_ptr = (LocalView_p2r9g_b12_01_0033ae94_tmp *) (((u8 *) node_ptr) + 1);
        state = *cursor;
      }

      *((u8 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) target_ptr)) + ((u32) ((__UINTPTR_TYPE__) value)))) + 0x20))) = 1;
    }
  }
  offset = value->s32_28;
  item_ptr = (void *) (value_bytes + (((s32) ((__INTPTR_TYPE__) target_ptr)) * 4));
  item_ptr->u32_10 = (u32) word;
  value->s32_28 = offset + 1;
  GT_STORE_P(item_ptr->ptr_0 , (void *) object_ptr);
  object_ptr->u32_4 = 0;
  if (target_ptr != 0)
  {
    aux_ptr = (LocalView_p2r9g_b12_01_0033ae94_tmp5 *) (((u8 *) target_ptr) + (-1));
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) aux_ptr)))
    {
      owner_ptr = (void *) (value_bytes + (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 4));
      cursor = (void *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) value)) + ((u32) ((__UINTPTR_TYPE__) target_ptr)))) + 0x1f));
      node_ptr = 0;
      do
      {
        record_ptr = (LocalView_p2r9g_b12_01_0033ae94_tmp2 *) ((__INTPTR_TYPE__) (((u8 *) aux_ptr) - ((u8 *) node_ptr)));
        node_ptr = (LocalView_p2r9g_b12_01_0033ae94_tmp *) (((u8 *) node_ptr) + 1);
        if (((((s32) (__INTPTR_TYPE__) (((void *) record_ptr))) < ((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, value->voidptr_24)))) && ((*cursor) != '\0')) && ((record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033ae94_tmp5, owner_ptr->ptr_0), record_ptr != 0)))
        {
          GT_STORE_P(record_ptr->ptr_8 , (void *) object_ptr);
          GT_STORE_P(object_ptr->ptr_4 , (void *) ((void *) record_ptr));
          break;
        }
        owner_ptr = (LocalView_p2r9g_b12_01_0033ae94_ptr4 *) (((u8 *) owner_ptr) + (-4));
        cursor = (void *) (((u8 *) cursor) + (-1));
      }
      while (((void *) target_ptr) != node_ptr);
    }
  }
  scan_ptr = (LocalView_p2r9g_b12_01_0033ae94_tmp5 *) (((u8 *) target_ptr) + 1);
  object_ptr->u32_8 = 0;
  if (((u32) ((__UINTPTR_TYPE__) scan_ptr)) < 4)
  {
    owner_ptr = (void *) (value_bytes + (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 4));
    cursor = (void *) ((((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) value_bytes + (u32) (__UINTPTR_TYPE__) target_ptr))) + 0x21);
    do
    {
      if (((((s32) ((__INTPTR_TYPE__) scan_ptr)) < value->s32_24) && ((-1) < ((s32) ((__INTPTR_TYPE__) scan_ptr)))) && (((*cursor) != '\0') && ((target_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033ae94_tmp5, owner_ptr->ptr_0), target_ptr != 0))))
      {
        GT_STORE_P(target_ptr->ptr_4 , (void *) object_ptr);
        GT_STORE_P(object_ptr->ptr_8 , (void *) ((void *) target_ptr));
        return;
      }
      scan_ptr = scan_ptr + 1;
      owner_ptr = (void *) (((u8 *) owner_ptr) + 4);
      cursor = cursor + 1;
    }
    while (scan_ptr != ((void *) ((__INTPTR_TYPE__) 4)));
  }
  return;
}
