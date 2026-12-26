/* GT PSP EBOOT 0x0015def0 - leaf helper */
#include "p2r8_b05_00.h"
void p2r8_p2r8_b05_00_0015def0(Arg0Object_ed1d13 *object, u32 value2, s32 value3, s32 *object4, s32 value5, s32 value6, s32 value7, s32 value8, Arg8Object_37ff58 *object9)
{
  Frame_0015def0 frame;
  LocalView_p2r8_b05_00_0015def0_ptr *object_ptr;
  LocalView_p2r8_b05_00_0015def0_ptr2 *item_ptr;
  s32 *aux_ptr;
  LocalView_p2r8_b05_00_0015def0_ptr4 *node_ptr;
  s32 offset;
  LocalView_p2r8_b05_00_0015def0_tmp2 *record_ptr;
  LocalView_p2r8_b05_00_0015def0_ptr5 *owner_ptr;
  owner_ptr = GT_LOAD_P(LocalView_p2r8_b05_00_0015def0_ptr5, object9->ptr_4);
  record_ptr = GT_LOAD_P(LocalView_p2r8_b05_00_0015def0_tmp2, object9->ptr_0);
  if (owner_ptr != 0)
  {
    GT_STORE_P(owner_ptr->ptr_4 , (void *) (GT_LOAD_P(void, owner_ptr->ptr_4) + 1));
  }
  frame.slot_40 = value3;
  GT_STORE_P(frame.slot_3c , (void *) object4);
  object_ptr = FUN_0035e344(0x88);
  FUN_002bc640(object_ptr);
  object_ptr->s32_30 = (s32) gt_u32_from_ptr((const void *)gen_func_003def7c);
  GT_STORE_P(object_ptr->ptr_0 , (Vtable_0015def0_ptr *) gen_tbl_004c2868);
  GT_STORE_P(object_ptr->ptr_38 , record_ptr);
  object_ptr->s32_20 = 0;
  object_ptr->s32_24 = 0;
  object_ptr->s32_28 = 0;
  object_ptr->s32_2c = 0;
  object_ptr->s32_34 = 0;
  GT_STORE_P(object_ptr->ptr_3c , owner_ptr);
  if (owner_ptr != 0)
  {
    GT_STORE_P(owner_ptr->ptr_4 , (void *) (GT_LOAD_P(void, owner_ptr->ptr_4) + 1));
  }
  object_ptr->s32_40 = object->s32_0;
  record_ptr = GT_LOAD_P(LocalView_p2r8_b05_00_0015def0_tmp2, object->ptr_4);
  GT_STORE_P(object_ptr->ptr_44 , record_ptr);
  if (record_ptr != 0)
  {
    record_ptr->s32_4 = record_ptr->s32_4 + 1;
  }
  object_ptr->s32_48 = object->s32_8;
  record_ptr = GT_LOAD_P(LocalView_p2r8_b05_00_0015def0_tmp2, object->ptr_c);
  GT_STORE_P(object_ptr->ptr_4c , record_ptr);
  if (record_ptr != 0)
  {
    record_ptr->s32_4 = record_ptr->s32_4 + 1;
  }
  FUN_0038fcd8(((void *) object_ptr) + 0x50, value2, frame.slot_50);
  object_ptr->s32_58 = value5;
  object_ptr->s32_54 = frame.slot_40;
  object_ptr->s32_5c = value6;
  object_ptr->s32_60 = value7;
  object_ptr->s32_64 = value8;
  object_ptr->s32_70 = 0;
  object_ptr->s32_74 = 0;
  object_ptr->s32_78 = 0;
  object_ptr->s32_7c = 0;
  object_ptr->s32_80 = 0;
  object_ptr->s32_84 = 0;
  record_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b05_00_0015def0_tmp2, frame.slot_3c)->voidptr_0);
  FUN_00330888(record_ptr);
  record_ptr->s32_2c = record_ptr->s32_2c + 1;
  FUN_00330b24(record_ptr);
  GT_STORE_P(frame.slot_4c , object_ptr);
  FUN_00330888(record_ptr);
  record_ptr->s32_2c = record_ptr->s32_2c + 1;
  FUN_00330b24(record_ptr);
  FUN_00330888(record_ptr);
  record_ptr->s32_2c = record_ptr->s32_2c + 1;
  FUN_00330b24(record_ptr);
  item_ptr = FUN_0035e344(0x14);
  item_ptr->s32_4 = 1;
  item_ptr->s32_8 = 1;
  GT_STORE_P(item_ptr->ptr_0 , (Vtable_0015def0_ptr2 *) gen_tbl_004c28a8);
  GT_STORE_P(item_ptr->ptr_c , object_ptr);
  GT_STORE_P(item_ptr->ptr_10 , record_ptr);
  FUN_00330888(record_ptr);
  record_ptr->s32_2c = record_ptr->s32_2c + 1;
  FUN_00330b24(record_ptr);
  GT_STORE_P(frame.slot_48[0] , (void *) item_ptr);
  FUN_00330888(record_ptr);
  if (record_ptr->s32_2c == 0)
  {
    FUN_00330b24(record_ptr);
    node_ptr = GT_LOAD_P(void, record_ptr->voidptr_38);
    if (node_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0015def0_2, GT_LOAD_P(Vtable_0015def0_ptr4, node_ptr->ptr_0)->ptr_0)(node_ptr, GT_LOAD_P(void, record_ptr->voidptr_34), 0);
      record_ptr->u32_38 = 0;
      record_ptr->u32_34 = 0;
    }
    thunk_FUN_003306b4(record_ptr);
    FUN_00360654(record_ptr);
  }
  else
  {
    node_ptr = 0;
    item_ptr = 0;
    record_ptr->s32_2c = record_ptr->s32_2c + (-1);
    if (record_ptr->s32_2c == 0)
    {
      aux_ptr = GT_LOAD_P(void, record_ptr->voidptr_34);
      if (aux_ptr != 0)
      {
        node_ptr = GT_LOAD_P(void, record_ptr->voidptr_38);
        record_ptr->u32_34 = 0;
        record_ptr->u32_38 = 0;
        item_ptr = (void *) aux_ptr;
      }
      if (record_ptr->s8_30 != '\0')
      {
        FUN_00330c1c(record_ptr);
      }
    }
    FUN_00330b24(record_ptr);
    if (item_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0015def0_1, GT_LOAD_P(Vtable_0015def0_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    }
    if (node_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0015def0_2, GT_LOAD_P(Vtable_0015def0_ptr4, node_ptr->ptr_0)->ptr_0)(node_ptr, item_ptr, 0);
    }
  }
  if (GT_LOAD_P(LocalView_p2r8_b05_00_0015def0_ptr, frame.slot_48[0]) == 0)
  {
    GT_LOAD_FN(Vcall_0015def0_1, GT_LOAD_P(Vtable_0015def0_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
  }
  FUN_00330888(record_ptr);
  if (record_ptr->s32_2c == 0)
  {
    FUN_00330b24(record_ptr);
    node_ptr = GT_LOAD_P(void, record_ptr->voidptr_38);
    if (node_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0015def0_2, GT_LOAD_P(Vtable_0015def0_ptr4, node_ptr->ptr_0)->ptr_0)(node_ptr, GT_LOAD_P(void, record_ptr->voidptr_34), 0);
      record_ptr->u32_38 = 0;
      record_ptr->u32_34 = 0;
    }
    thunk_FUN_003306b4(record_ptr);
    FUN_00360654(record_ptr);
  }
  else
  {
    node_ptr = 0;
    item_ptr = 0;
    record_ptr->s32_2c = record_ptr->s32_2c + (-1);
    if (record_ptr->s32_2c == 0)
    {
      aux_ptr = GT_LOAD_P(void, record_ptr->voidptr_34);
      if (aux_ptr != 0)
      {
        node_ptr = GT_LOAD_P(void, record_ptr->voidptr_38);
        record_ptr->u32_34 = 0;
        record_ptr->u32_38 = 0;
        item_ptr = (void *) aux_ptr;
      }
      if (record_ptr->s8_30 != '\0')
      {
        FUN_00330c1c(record_ptr);
      }
    }
    FUN_00330b24(record_ptr);
    if (item_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0015def0_1, GT_LOAD_P(Vtable_0015def0_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    }
    if (node_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0015def0_2, GT_LOAD_P(Vtable_0015def0_ptr4, node_ptr->ptr_0)->ptr_0)(node_ptr, item_ptr, object_ptr);
    }
  }
  FUN_003dc79c(frame.slot_48, &object_ptr->s32_20, object_ptr);
  FUN_003def7c(GT_LOAD_P(LocalView_p2r8_b05_00_0015def0_ptr, frame.slot_4c));
  object_ptr = GT_LOAD_P(LocalView_p2r8_b05_00_0015def0_ptr, frame.slot_48[0]);
  if ((GT_LOAD_P(LocalView_p2r8_b05_00_0015def0_ptr, frame.slot_48[0]) != 0) && ((offset = ((u32 *) GT_LOAD_P(LocalView_p2r8_b05_00_0015def0_ptr, frame.slot_48[0]))[1], ((u32 *) GT_LOAD_P(LocalView_p2r8_b05_00_0015def0_ptr, frame.slot_48[0]))[1] = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_0015def0_1, GT_LOAD_P(Vtable_0015def0_obj1, ((LocalView_p2r8_b05_00_0015def0_obj1 *) GT_LOAD_P(LocalView_p2r8_b05_00_0015def0_ptr, frame.slot_48[0]))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r8_b05_00_0015def0_ptr, frame.slot_48[0]));
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0015def0_1, GT_LOAD_P(Vtable_0015def0_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  FUN_00330888(record_ptr);
  if (record_ptr->s32_2c == 0)
  {
    FUN_00330b24(record_ptr);
    node_ptr = GT_LOAD_P(void, record_ptr->voidptr_38);
    if (node_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0015def0_2, GT_LOAD_P(Vtable_0015def0_ptr4, node_ptr->ptr_0)->ptr_0)(node_ptr, GT_LOAD_P(void, record_ptr->voidptr_34), 0);
      record_ptr->u32_38 = 0;
      record_ptr->u32_34 = 0;
    }
    thunk_FUN_003306b4(record_ptr);
    FUN_00360654(record_ptr);
  }
  else
  {
    node_ptr = 0;
    object_ptr = 0;
    record_ptr->s32_2c = record_ptr->s32_2c + (-1);
    if (record_ptr->s32_2c == 0)
    {
      item_ptr = GT_LOAD_P(void, record_ptr->voidptr_34);
      if (item_ptr != 0)
      {
        node_ptr = GT_LOAD_P(void, record_ptr->voidptr_38);
        record_ptr->u32_34 = 0;
        record_ptr->u32_38 = 0;
        object_ptr = (void *) item_ptr;
      }
      if (record_ptr->s8_30 != '\0')
      {
        FUN_00330c1c(record_ptr);
      }
    }
    FUN_00330b24(record_ptr);
    if (object_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0015def0_1, GT_LOAD_P(Vtable_0015def0_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    }
    if (node_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0015def0_2, GT_LOAD_P(Vtable_0015def0_ptr4, node_ptr->ptr_0)->ptr_0)(node_ptr, object_ptr, 0);
    }
  }
  if ((owner_ptr != 0) && ((record_ptr = GT_LOAD_P(LocalView_p2r8_b05_00_0015def0_tmp2, owner_ptr->ptr_4), GT_STORE_P(owner_ptr->ptr_4 , ((void *) record_ptr) + (-1)), record_ptr == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_0015def0_1, GT_LOAD_P(Vtable_0015def0_ptr5, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
    record_ptr = GT_LOAD_P(LocalView_p2r8_b05_00_0015def0_tmp2, owner_ptr->ptr_8);
    GT_STORE_P(owner_ptr->ptr_8 , ((void *) record_ptr) + (-1));
    if (record_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_0015def0_1, GT_LOAD_P(Vtable_0015def0_ptr5, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
    }
  }
  return;
}
