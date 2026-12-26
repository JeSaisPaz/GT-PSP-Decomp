/* GT PSP EBOOT 0x0010678c - leaf helper */
#include "p2r5_b04_00.h"
void p2r5_p2r5_b04_00_0010678c(s32 value, Arg1Object_c63662 *object2, u32 value3, u32 value4_word, Arg4Object_a3f593 *object5, Arg5Object_35bf9e *object6)
{
  u8 value4 = (u8) value4_word;
  Frame_0010678c frame;
  LocalView_p2r5_b04_00_0010678c_ptr *object_ptr;
  LocalView_p2r5_b04_00_0010678c_ptr2 *item_ptr;
  s32 *aux_ptr;
  LocalView_p2r5_b04_00_0010678c_ptr4 *node_ptr;
  s32 offset;
  LocalView_p2r5_b04_00_0010678c_tmp2 *record_ptr;
  LocalView_p2r5_b04_00_0010678c_ptr5 *owner_ptr;
  owner_ptr = GT_LOAD_P(LocalView_p2r5_b04_00_0010678c_ptr5, object6->ptr_4);
  record_ptr = GT_LOAD_P(LocalView_p2r5_b04_00_0010678c_tmp2, object6->ptr_0);
  if (owner_ptr != 0)
  {
    GT_STORE_P(owner_ptr->ptr_4 , (void *) (GT_LOAD_P(void, owner_ptr->ptr_4) + 1));
  }
  object_ptr = FUN_0035e344(0x14c);
  FUN_002bc640(object_ptr);
  object_ptr->s32_30 = (s32) gt_u32_from_ptr((const void *)gen_func_003d3974);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004c1608);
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
  object_ptr->s32_40 = value;
  object_ptr->s32_44 = object2->s32_0;
  record_ptr = GT_LOAD_P(LocalView_p2r5_b04_00_0010678c_tmp2, object2->ptr_4);
  GT_STORE_P(object_ptr->ptr_48 , record_ptr);
  if (record_ptr != 0)
  {
    record_ptr->s32_4 = record_ptr->s32_4 + 1;
  }
  object_ptr->s32_4c = object2->s32_8;
  record_ptr = GT_LOAD_P(LocalView_p2r5_b04_00_0010678c_tmp2, object2->ptr_c);
  GT_STORE_P(object_ptr->ptr_50 , record_ptr);
  if (record_ptr != 0)
  {
    record_ptr->s32_4 = record_ptr->s32_4 + 1;
  }
  FUN_0038fcd8(&object_ptr->s32_54, value3, frame.slot_40);
  object_ptr->s32_64 = 0;
  object_ptr->s32_68 = 0;
  object_ptr->s32_13c = 0;
  object_ptr->s32_140 = 0;
  object_ptr->s32_144 = 0;
  object_ptr->s32_148 = 0;
  if (value4 != '\0')
  {
    record_ptr = FUN_00106d68(((void *) object_ptr) + 0x58, &object_ptr->s32_68, object_ptr->s32_54);
    GT_STORE_P(object_ptr->ptr_64 , (void *) ((void *) record_ptr));
  }
  record_ptr = GT_LOAD_P(LocalView_p2r5_b04_00_0010678c_tmp2, object5->ptr_0);
  FUN_00330888(record_ptr);
  record_ptr->s32_2c = record_ptr->s32_2c + 1;
  FUN_00330b24(record_ptr);
  GT_STORE_P(frame.slot_3c , object_ptr);
  FUN_00330888(record_ptr);
  record_ptr->s32_2c = record_ptr->s32_2c + 1;
  FUN_00330b24(record_ptr);
  FUN_00330888(record_ptr);
  record_ptr->s32_2c = record_ptr->s32_2c + 1;
  FUN_00330b24(record_ptr);
  item_ptr = FUN_0035e344(0x14);
  item_ptr->s32_4 = 1;
  item_ptr->s32_8 = 1;
  GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004c1648);
  GT_STORE_P(item_ptr->ptr_c , object_ptr);
  GT_STORE_P(item_ptr->ptr_10 , record_ptr);
  FUN_00330888(record_ptr);
  record_ptr->s32_2c = record_ptr->s32_2c + 1;
  FUN_00330b24(record_ptr);
  GT_STORE_P(frame.slot_38[0] , (void *) item_ptr);
  FUN_00330888(record_ptr);
  if (record_ptr->s32_2c == 0)
  {
    FUN_00330b24(record_ptr);
    node_ptr = GT_LOAD_P(void, record_ptr->voidptr_38);
    if (node_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0010678c_2, GT_LOAD_P(Vtable_0010678c_ptr4, node_ptr->ptr_0)->ptr_0)(node_ptr, GT_LOAD_P(void, record_ptr->voidptr_34), 0);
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
      GT_LOAD_FN(Vcall_0010678c_1, GT_LOAD_P(Vtable_0010678c_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    }
    if (node_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0010678c_2, GT_LOAD_P(Vtable_0010678c_ptr4, node_ptr->ptr_0)->ptr_0)(node_ptr, item_ptr, 0);
    }
  }
  if (GT_LOAD_P(LocalView_p2r5_b04_00_0010678c_ptr, frame.slot_38[0]) == 0)
  {
    GT_LOAD_FN(Vcall_0010678c_1, GT_LOAD_P(Vtable_0010678c_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
  }
  FUN_00330888(record_ptr);
  if (record_ptr->s32_2c == 0)
  {
    FUN_00330b24(record_ptr);
    node_ptr = GT_LOAD_P(void, record_ptr->voidptr_38);
    if (node_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0010678c_2, GT_LOAD_P(Vtable_0010678c_ptr4, node_ptr->ptr_0)->ptr_0)(node_ptr, GT_LOAD_P(void, record_ptr->voidptr_34), 0);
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
      GT_LOAD_FN(Vcall_0010678c_1, GT_LOAD_P(Vtable_0010678c_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    }
    if (node_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0010678c_2, GT_LOAD_P(Vtable_0010678c_ptr4, node_ptr->ptr_0)->ptr_0)(node_ptr, item_ptr, object_ptr);
    }
  }
  FUN_003d268c(frame.slot_38, &object_ptr->s32_20, object_ptr);
  FUN_003d3974(GT_LOAD_P(LocalView_p2r5_b04_00_0010678c_ptr, frame.slot_3c));
  object_ptr = GT_LOAD_P(LocalView_p2r5_b04_00_0010678c_ptr, frame.slot_38[0]);
  if ((GT_LOAD_P(LocalView_p2r5_b04_00_0010678c_ptr, frame.slot_38[0]) != 0) && ((offset = ((u32 *) GT_LOAD_P(LocalView_p2r5_b04_00_0010678c_ptr, frame.slot_38[0]))[1], ((u32 *) GT_LOAD_P(LocalView_p2r5_b04_00_0010678c_ptr, frame.slot_38[0]))[1] = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_0010678c_1, GT_LOAD_P(Vtable_0010678c_obj1, ((LocalView_p2r5_b04_00_0010678c_obj1 *) GT_LOAD_P(LocalView_p2r5_b04_00_0010678c_ptr, frame.slot_38[0]))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r5_b04_00_0010678c_ptr, frame.slot_38[0]));
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0010678c_1, GT_LOAD_P(Vtable_0010678c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  FUN_00330888(record_ptr);
  if (record_ptr->s32_2c == 0)
  {
    FUN_00330b24(record_ptr);
    node_ptr = GT_LOAD_P(void, record_ptr->voidptr_38);
    if (node_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0010678c_2, GT_LOAD_P(Vtable_0010678c_ptr4, node_ptr->ptr_0)->ptr_0)(node_ptr, GT_LOAD_P(void, record_ptr->voidptr_34), 0);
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
      GT_LOAD_FN(Vcall_0010678c_1, GT_LOAD_P(Vtable_0010678c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    }
    if (node_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0010678c_2, GT_LOAD_P(Vtable_0010678c_ptr4, node_ptr->ptr_0)->ptr_0)(node_ptr, object_ptr, 0);
    }
  }
  if ((owner_ptr != 0) && ((record_ptr = GT_LOAD_P(LocalView_p2r5_b04_00_0010678c_tmp2, owner_ptr->ptr_4), GT_STORE_P(owner_ptr->ptr_4 , ((void *) record_ptr) + (-1)), record_ptr == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_0010678c_1, GT_LOAD_P(Vtable_0010678c_ptr5, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
    record_ptr = GT_LOAD_P(LocalView_p2r5_b04_00_0010678c_tmp2, owner_ptr->ptr_8);
    GT_STORE_P(owner_ptr->ptr_8 , ((void *) record_ptr) + (-1));
    if (record_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_0010678c_1, GT_LOAD_P(Vtable_0010678c_ptr5, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
    }
  }
  return;
}
