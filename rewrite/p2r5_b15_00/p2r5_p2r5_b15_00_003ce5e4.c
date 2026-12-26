/* GT PSP EBOOT 0x003ce5e4 - leaf helper */
#include "p2r5_b15_00.h"
Arg0Object_25f18c *p2r5_p2r5_b15_00_003ce5e4(Arg0Object_25f18c *object, s32 value2, void *value3, void *value4, Arg4Object_3bccb9 *object5)
{
  LocalView_p2r5_b15_00_003ce5e4_ptr *object_ptr;
  LocalView_p2r5_b15_00_003ce5e4_ptr2 *item_ptr;
  s32 state;
  s32 *aux_ptr;
  s32 *temp_ptr;
  LocalView_p2r5_b15_00_003ce5e4_ptr5 *node_ptr;
  LocalView_p2r5_b15_00_003ce5e4_tmp2 *record_ptr;
  temp_ptr = (void *) (&object->ptr_4);
  object_ptr = FUN_0035e344(0xa4);
  FUN_002bc640(object_ptr);
  object_ptr->s32_20 = 0;
  object_ptr->s32_24 = 0;
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004c13a0);
  object_ptr->s32_30 = (s32) gt_u32_from_ptr((const void *)gen_func_003ccc84);
  object_ptr->s32_38 = value2;
  object_ptr->s32_28 = 0;
  object_ptr->s32_2c = 0;
  object_ptr->s32_34 = 0;
  object_ptr->s32_80 = 0;
  object_ptr->s32_84 = 0;
  object_ptr->s32_88 = 0;
  object_ptr->s32_8c = 0;
  object_ptr->s32_94 = 0;
  object_ptr->s32_98 = 0;
  object_ptr->s32_9c = 0;
  object_ptr->s32_a0 = 0;
  FUN_0043_00377b6c(((void *) object_ptr) + 0x3c, value3);
  FUN_0043_00377b6c(((void *) object_ptr) + 0x5c, value4);
  record_ptr = GT_LOAD_P(LocalView_p2r5_b15_00_003ce5e4_tmp2, object5->ptr_0);
  FUN_00330888(record_ptr);
  record_ptr->s32_2c = record_ptr->s32_2c + 1;
  FUN_00330b24(record_ptr);
  GT_STORE_P(object->ptr_0 , object_ptr);
  FUN_00330888(record_ptr);
  record_ptr->s32_2c = record_ptr->s32_2c + 1;
  FUN_00330b24(record_ptr);
  FUN_00330888(record_ptr);
  record_ptr->s32_2c = record_ptr->s32_2c + 1;
  FUN_00330b24(record_ptr);
  item_ptr = FUN_0035e344(0x14);
  item_ptr->u32_4 = 1;
  item_ptr->u32_8 = 1;
  GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004c13e0);
  GT_STORE_P(item_ptr->ptr_c , object_ptr);
  GT_STORE_P(item_ptr->ptr_10 , record_ptr);
  FUN_00330888(record_ptr);
  record_ptr->s32_2c = record_ptr->s32_2c + 1;
  FUN_00330b24(record_ptr);
  GT_STORE_P(object->ptr_4 , item_ptr);
  FUN_00330888(record_ptr);
  if (record_ptr->s32_2c == 0)
  {
    FUN_00330b24(record_ptr);
    item_ptr = GT_LOAD_P(void, record_ptr->voidptr_38);
    if (item_ptr != 0)
    {
      GT_LOAD_FN(Vcall_003ce5e4_1, GT_LOAD_P(Vtable_003ce5e4_ptr2, item_ptr->ptr_0)->ptr_0)(item_ptr, GT_LOAD_P(void, record_ptr->voidptr_34));
      record_ptr->u32_38 = 0;
      record_ptr->u32_34 = 0;
    }
    thunk_FUN_003306b4(record_ptr);
    FUN_00360654(record_ptr);
    state = *temp_ptr;
  }
  else
  {
    item_ptr = 0;
    node_ptr = 0;
    record_ptr->s32_2c = record_ptr->s32_2c + (-1);
    if (record_ptr->s32_2c == 0)
    {
      aux_ptr = GT_LOAD_P(void, record_ptr->voidptr_34);
      if (aux_ptr != 0)
      {
        item_ptr = GT_LOAD_P(void, record_ptr->voidptr_38);
        record_ptr->u32_34 = 0;
        record_ptr->u32_38 = 0;
        node_ptr = (void *) aux_ptr;
      }
      if (record_ptr->s8_30 != '\0')
      {
        FUN_00330c1c(record_ptr);
      }
    }
    FUN_00330b24(record_ptr);
    if (node_ptr != 0)
    {
      GT_LOAD_FN(Vcall_003ce5e4_2, GT_LOAD_P(Vtable_003ce5e4_ptr5, node_ptr->ptr_0)->ptr_8)(node_ptr);
    }
    if (item_ptr != 0)
    {
      GT_LOAD_FN(Vcall_003ce5e4_1, GT_LOAD_P(Vtable_003ce5e4_ptr2, item_ptr->ptr_0)->ptr_0)(item_ptr, node_ptr);
    }
    state = *temp_ptr;
  }
  if (state == 0)
  {
    GT_LOAD_FN(Vcall_003ce5e4_2, GT_LOAD_P(Vtable_003ce5e4_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
  }
  FUN_00330888(record_ptr);
  if (record_ptr->s32_2c == 0)
  {
    FUN_00330b24(record_ptr);
    item_ptr = GT_LOAD_P(void, record_ptr->voidptr_38);
    if (item_ptr != 0)
    {
      GT_LOAD_FN(Vcall_003ce5e4_1, GT_LOAD_P(Vtable_003ce5e4_ptr2, item_ptr->ptr_0)->ptr_0)(item_ptr, GT_LOAD_P(void, record_ptr->voidptr_34));
      record_ptr->u32_38 = 0;
      record_ptr->u32_34 = 0;
    }
    thunk_FUN_003306b4(record_ptr);
    FUN_00360654(record_ptr);
  }
  else
  {
    item_ptr = 0;
    node_ptr = 0;
    record_ptr->s32_2c = record_ptr->s32_2c + (-1);
    if (record_ptr->s32_2c == 0)
    {
      aux_ptr = GT_LOAD_P(void, record_ptr->voidptr_34);
      if (aux_ptr != 0)
      {
        item_ptr = GT_LOAD_P(void, record_ptr->voidptr_38);
        record_ptr->u32_34 = 0;
        record_ptr->u32_38 = 0;
        node_ptr = (void *) aux_ptr;
      }
      if (record_ptr->s8_30 != '\0')
      {
        FUN_00330c1c(record_ptr);
      }
    }
    FUN_00330b24(record_ptr);
    if (node_ptr != 0)
    {
      GT_LOAD_FN(Vcall_003ce5e4_2, GT_LOAD_P(Vtable_003ce5e4_ptr5, node_ptr->ptr_0)->ptr_8)(node_ptr);
    }
    if (item_ptr != 0)
    {
      GT_LOAD_FN(Vcall_003ce5e4_1, GT_LOAD_P(Vtable_003ce5e4_ptr2, item_ptr->ptr_0)->ptr_0)(item_ptr, node_ptr);
    }
  }
  FUN_003cb958(temp_ptr, &object_ptr->s32_20, object_ptr);
  FUN_00330888(record_ptr);
  if (record_ptr->s32_2c == 0)
  {
    FUN_00330b24(record_ptr);
    item_ptr = GT_LOAD_P(void, record_ptr->voidptr_38);
    if (item_ptr != 0)
    {
      GT_LOAD_FN(Vcall_003ce5e4_1, GT_LOAD_P(Vtable_003ce5e4_ptr2, item_ptr->ptr_0)->ptr_0)(item_ptr, GT_LOAD_P(void, record_ptr->voidptr_34));
      record_ptr->u32_38 = 0;
      record_ptr->u32_34 = 0;
    }
    thunk_FUN_003306b4(record_ptr);
    FUN_00360654(record_ptr);
  }
  else
  {
    item_ptr = 0;
    object_ptr = 0;
    record_ptr->s32_2c = record_ptr->s32_2c + (-1);
    if (record_ptr->s32_2c == 0)
    {
      temp_ptr = GT_LOAD_P(void, record_ptr->voidptr_34);
      if (temp_ptr != 0)
      {
        item_ptr = GT_LOAD_P(void, record_ptr->voidptr_38);
        record_ptr->u32_34 = 0;
        record_ptr->u32_38 = 0;
        object_ptr = (void *) temp_ptr;
      }
      if (record_ptr->s8_30 != '\0')
      {
        FUN_00330c1c(record_ptr);
      }
    }
    FUN_00330b24(record_ptr);
    if (object_ptr != 0)
    {
      GT_LOAD_FN(Vcall_003ce5e4_2, GT_LOAD_P(Vtable_003ce5e4_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    }
    if (item_ptr != 0)
    {
      GT_LOAD_FN(Vcall_003ce5e4_1, GT_LOAD_P(Vtable_003ce5e4_ptr2, item_ptr->ptr_0)->ptr_0)(item_ptr, object_ptr);
    }
  }
  return object;
}
