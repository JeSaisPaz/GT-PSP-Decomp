/* GT PSP EBOOT 0x0033b4d0 - leaf helper */
#include "p2r9g_b12_01.h"
void p2r9g_p2r9g_b12_01_0033b4d0(Arg0Object_2460d8 *value, s32 value2)
{
  LocalView_p2r9g_b12_01_0033b4d0_tmp *object_ptr;
  void *aux_ptr;
  s8 *cursor;
  LocalView_p2r9g_b12_01_0033b4d0_tmp3 *item_ptr;
  u32 result;
  LocalView_p2r9g_b12_01_0033b4d0_tmp5 *node_ptr;
  s32 offset;
  void *temp_ptr;
  LocalView_p2r9g_b12_01_0033b4d0_ptr2 *record_ptr;
  u32 delta;
  LocalView_p2r9g_b12_01_0033b4d0_ptr3 *owner_ptr;
  u8 *value_bytes = (u8 *) value;
  temp_ptr = (void *) GT_LOAD_P(void, value->voidptr_24);
  if (temp_ptr != 0)
  {
    node_ptr = 0;
    aux_ptr = value;
    item_ptr = (void *) value;
    do
    {
      cursor = (void *) (((u8 *) aux_ptr) + 0x20);
      aux_ptr = ((u8 *) aux_ptr) + 1;
      if (((*cursor) != '\0') && (value2 == item_ptr->s32_10))
      {
        if (((s32) ((__UINTPTR_TYPE__) node_ptr)) < 0)
        {
          return;
        }
        owner_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) gt_ptr_from_u32(gt_u32_from_ptr((void *) value) + (u32) (((s32) ((__INTPTR_TYPE__) node_ptr)) * 4)))));
        if (owner_ptr == 0)
        {
          return;
        }
        aux_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_0);
        if (aux_ptr == 0)
        {
          return;
        }
        if (temp_ptr == 0)
        {
          result = value->u32_2c;
          goto label_1;
        }
        offset = 0;
        item_ptr = (void *) value;
        node_ptr = (void *) value;
        goto label_2;
      }
      node_ptr = ((void *) node_ptr) + 1;
      item_ptr = (void *) (&item_ptr->ptr_4);
    }
    while (temp_ptr != node_ptr);
  }
  return;
  while (1)
  {
    offset = offset + 1;
    node_ptr = ((void *) node_ptr) + 4;
    if (((u32) ((__UINTPTR_TYPE__) temp_ptr)) == ((u32) offset))
      break;
    label_2:
    cursor = ((void *) item_ptr) + 0x20;

    item_ptr = ((void *) item_ptr) + 1;
    if (((*cursor) != '\0') && (value2 == node_ptr->s32_10))
    {
      if (offset < 0)
      {
        result = value->u32_2c;
        goto label_1;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033b4d0_tmp3, value->ptr_28);
      node_ptr = (LocalView_p2r9g_b12_01_0033b4d0_tmp5 *) ((__INTPTR_TYPE__) (offset + (-1)));
      *((u32 *) (value_bytes + (offset * 4))) = 0;
      *((value_bytes + offset) + 0x20) = 0;
      GT_STORE_P(value->ptr_28 , (LocalView_p2r9g_b12_01_0033b4d0_tmp3 *) (((u8 *) item_ptr) + (-1)));
      if (((s32) ((__UINTPTR_TYPE__) node_ptr)) < 0)
        goto label_3;
      record_ptr = (void *) (value_bytes + (((s32) ((__INTPTR_TYPE__) node_ptr)) * 4));
      cursor = (void *) ((value_bytes + offset) + 0x1f);
      item_ptr = 0;
      goto label_4;
    }
  }

  result = value->u32_2c;
  goto label_1;
  while (1)
  {
    record_ptr = (LocalView_p2r9g_b12_01_0033b4d0_ptr2 *) (((u8 *) record_ptr) + (-4));
    cursor = (void *) (((u8 *) cursor) + (-1));
    if (((u32) offset) == ((u32) ((__UINTPTR_TYPE__) item_ptr)))
      break;
    label_4:
    object_ptr = (LocalView_p2r9g_b12_01_0033b4d0_tmp *) ((__INTPTR_TYPE__) (((u8 *) node_ptr) - ((u8 *) item_ptr)));

    item_ptr = (void *) (((u8 *) item_ptr) + 1);
    if (((((s32) (__INTPTR_TYPE__) ((void *) object_ptr)) < ((s32) (__INTPTR_TYPE__) temp_ptr)) && ((*cursor) != '\0')) && ((object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033b4d0_tmp3, record_ptr->ptr_0), object_ptr != 0)))
    {
      delta = offset + 1;
      if (3 < delta)
      {
        object_ptr->u32_8 = 0;
        goto label_5;
      }
      record_ptr = (void *) (value_bytes + (delta * 4));
      cursor = (void *) ((value_bytes + offset) + 0x21);
      goto label_6;
    }
  }

  label_3:
  delta = offset + 1;

  if (3 < delta)
  {
    result = value->u32_2c;
    goto label_1;
  }
  record_ptr = (void *) (value_bytes + (delta * 4));
  cursor = (void *) ((value_bytes + offset) + 0x21);
  do
  {
    if (((((u32) ((s32) delta)) < ((u32) ((__UINTPTR_TYPE__) temp_ptr))) && ((-1) < ((s32) delta))) && (((*cursor) != '\0') && (GT_LOAD_P(LocalView_p2r9g_b12_01_0033b4d0_tmp3, record_ptr->ptr_0) != 0)))
    {
      GT_LOAD_P(LocalView_p2r9g_b12_01_0033b4d0_tmp3, record_ptr->ptr_0)->u32_4 = 0;
      break;
    }
    delta = delta + 1;
    record_ptr = (void *) (((u8 *) record_ptr) + 4);
    cursor = cursor + 1;
  }
  while (delta != 4);
  goto label_5;
  while (1)
  {
    delta = delta + 1;
    record_ptr = (void *) (((u8 *) record_ptr) + 4);
    cursor = cursor + 1;
    if (delta == 4)
      break;
    label_6:
    if (((((u32) ((s32) delta)) < ((u32) ((__UINTPTR_TYPE__) temp_ptr))) && ((-1) < ((s32) delta))) && (((*cursor) != '\0') && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033b4d0_tmp3, record_ptr->ptr_0), item_ptr != 0))))
    {
      GT_STORE_P(item_ptr->ptr_4 , (void *) object_ptr);
      GT_STORE_P(object_ptr->ptr_8 , (void *) ((void *) item_ptr));
      goto label_5;
    }

  }

  object_ptr->u32_8 = 0;
  label_5:
  result = value->u32_2c;

  label_1:
  FUN_00328e7c(result, aux_ptr);

  FUN_650c_00328e7c(value->u32_2c, owner_ptr);
  return;
}
