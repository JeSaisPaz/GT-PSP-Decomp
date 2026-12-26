/* GT PSP EBOOT 0x00102a44 - leaf helper */
#include "p2r9s_b04_00.h"
void fn_str_race_txs_00102a44(Arg0Object_59e766 *object, void *value2, u32 value3, Arg3Object_0407db *object4)
{
  Frame_00102a44 frame;
  u32 word;
  u32 value;
  LocalView_p2r9s_b04_00_00102a44_ptr *object_ptr;
  LocalView_p2r9s_b04_00_00102a44_ptr2 *item_ptr;
  LocalView_p2r9s_b04_00_00102a44_ptr3 *node_ptr;
  s32 *aux_ptr;
  void *cursor;
  LocalView_p2r9s_b04_00_00102a44_tmp4 *record_ptr;
  (void) value3;
  object_ptr = (void *) FUN_0035e344(0x15c);
  FUN_003d1870(object_ptr, value2);
  GT_STORE_P(object->ptr_0 , (void *) ((void *) object_ptr));
  item_ptr = (void *) FUN_0035e344(0x10);
  item_ptr->u32_4 = 1;
  GT_STORE_P(item_ptr->ptr_0 , (Vtable_00102a44_ptr2 *) gen_tbl_004c1518);
  item_ptr->u32_8 = 1;
  GT_STORE_P(item_ptr->ptr_c , (void *) object_ptr);
  GT_STORE_P(object->ptr_4 , (void *) item_ptr);
  if ((item_ptr == 0) && (object_ptr != 0))
  {
    GT_LOAD_FN(Vcall_00102a44_2, GT_LOAD_P(Vtable_00102a44_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr, object_ptr);
  }
  FUN_0038a380(&object->ptr_4, object_ptr, object_ptr);
  record_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  object_ptr = (void *) FUN_0035e344(0x88);
  FUN_002bc640(object_ptr);
  object_ptr->s32_30 = (s32) gt_u32_from_ptr((const void *)gen_func_003d0a8c);
  GT_STORE_P(object_ptr->ptr_38 , (void *) record_ptr);
  GT_STORE_P(object_ptr->ptr_0 , (Vtable_00102a44_ptr *) gen_tbl_004c1530);
  object_ptr->s32_20 = 0;
  object_ptr->s32_24 = 0;
  object_ptr->s32_28 = 0;
  object_ptr->s32_2c = 0;
  object_ptr->s32_34 = 0;
  object_ptr->s32_80 = 0;
  object_ptr->s32_84 = 0;
  value = (u32) GenLoadLE(gen_str_0049d6cc, 8, 4);
  word = (u32) GenLoadLE(gen_str_0049d6cc, 4, 4);
  object_ptr->s32_3c = (u32) GenLoadLE(gen_str_0049d6cc, 0, 4);
  object_ptr->s32_40 = word;
  object_ptr->s32_44 = value;
  object_ptr->s8_48 = gen_str_0049d6cc[0xc];
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_tmp4, object4->ptr_0);
  FUN_00330888(record_ptr);
  record_ptr->s32_2c = record_ptr->s32_2c + 1;
  FUN_00330b24(record_ptr);
  GT_STORE_P(frame.slot_28 , (void *) object_ptr);
  FUN_00330888(record_ptr);
  record_ptr->s32_2c = record_ptr->s32_2c + 1;
  FUN_00330b24(record_ptr);
  FUN_00330888(record_ptr);
  record_ptr->s32_2c = record_ptr->s32_2c + 1;
  FUN_00330b24(record_ptr);
  node_ptr = (void *) FUN_0035e344(0x14);
  node_ptr->s32_4 = 1;
  node_ptr->s32_8 = 1;
  GT_STORE_P(node_ptr->ptr_0 , (Vtable_00102a44_ptr3 *) gen_tbl_004c1570);
  GT_STORE_P(node_ptr->ptr_c , (void *) object_ptr);
  GT_STORE_P(node_ptr->ptr_10 , (void *) record_ptr);
  FUN_00330888(record_ptr);
  record_ptr->s32_2c = record_ptr->s32_2c + 1;
  FUN_00330b24(record_ptr);
  GT_STORE_P(frame.slot_24 , (void *) node_ptr);
  FUN_00330888(record_ptr);
  if (record_ptr->s32_2c == 0)
  {
    FUN_00330b24(record_ptr);
    item_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_38);
    if (item_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00102a44_3, GT_LOAD_P(Vtable_00102a44_ptr2, item_ptr->ptr_0)->ptr_0)(item_ptr, GT_LOAD_P(void, record_ptr->voidptr_34), 0);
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
      aux_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_34);
      if (aux_ptr != 0)
      {
        item_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_38);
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
      GT_LOAD_FN(Vcall_00102a44_1, GT_LOAD_P(Vtable_00102a44_ptr3, node_ptr->ptr_0)->ptr_8)(node_ptr);
    }
    if (item_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00102a44_3, GT_LOAD_P(Vtable_00102a44_ptr2, item_ptr->ptr_0)->ptr_0)(item_ptr, node_ptr, 0);
    }
  }
  if (GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_ptr, frame.slot_24) == 0)
  {
    GT_LOAD_FN(Vcall_00102a44_2, GT_LOAD_P(Vtable_00102a44_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr, 0);
  }
  FUN_00330888(record_ptr);
  if (record_ptr->s32_2c == 0)
  {
    FUN_00330b24(record_ptr);
    item_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_38);
    if (item_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00102a44_3, GT_LOAD_P(Vtable_00102a44_ptr2, item_ptr->ptr_0)->ptr_0)(item_ptr, GT_LOAD_P(void, record_ptr->voidptr_34), 0);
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
      aux_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_34);
      if (aux_ptr != 0)
      {
        item_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_38);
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
      GT_LOAD_FN(Vcall_00102a44_1, GT_LOAD_P(Vtable_00102a44_ptr3, node_ptr->ptr_0)->ptr_8)(node_ptr);
    }
    if (item_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00102a44_3, GT_LOAD_P(Vtable_00102a44_ptr2, item_ptr->ptr_0)->ptr_0)(item_ptr, node_ptr, object_ptr);
    }
  }
  FUN_003cf68c(&frame.slot_24, &object_ptr->s32_20, object_ptr);
  FUN_003d0a8c(GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_ptr, frame.slot_28));
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_ptr, frame.slot_24);
  if ((GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_ptr, frame.slot_24) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_ptr, frame.slot_24))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_ptr, frame.slot_24))[1], (void *) (cursor + (-1))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00102a44_1, GT_LOAD_P(Vtable_00102a44_obj1, ((LocalView_p2r9s_b04_00_00102a44_obj1 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_ptr, frame.slot_24))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_ptr, frame.slot_24));
    cursor = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_tmp4, object_ptr->ptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00102a44_1, GT_LOAD_P(Vtable_00102a44_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  FUN_00330888(record_ptr);
  if (record_ptr->s32_2c == 0)
  {
    FUN_00330b24(record_ptr);
    item_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_38);
    if (item_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00102a44_3, GT_LOAD_P(Vtable_00102a44_ptr2, item_ptr->ptr_0)->ptr_0)(item_ptr, GT_LOAD_P(void, record_ptr->voidptr_34), 0);
      record_ptr->u32_38 = 0;
      record_ptr->u32_34 = 0;
    }
    thunk_FUN_003306b4(record_ptr);
    FUN_00360654(record_ptr);
    frame.slot_30 = object->s32_0;
  }
  else
  {
    item_ptr = 0;
    object_ptr = 0;
    record_ptr->s32_2c = record_ptr->s32_2c + (-1);
    if (record_ptr->s32_2c == 0)
    {
      node_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_34);
      if (node_ptr != 0)
      {
        item_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_38);
        record_ptr->u32_34 = 0;
        record_ptr->u32_38 = 0;
        object_ptr = (void *) node_ptr;
      }
      if (record_ptr->s8_30 != '\0')
      {
        FUN_00330c1c(record_ptr);
      }
    }
    FUN_00330b24(record_ptr);
    if (object_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00102a44_1, GT_LOAD_P(Vtable_00102a44_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    }
    if (item_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00102a44_3, GT_LOAD_P(Vtable_00102a44_ptr2, item_ptr->ptr_0)->ptr_0)(item_ptr, object_ptr, 0);
    }
    frame.slot_30 = object->s32_0;
  }
  GT_STORE_P(frame.slot_2c , (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_ptr2, object->ptr_4));
  if (GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_tmp4, frame.slot_2c) != 0)
  {
    ((u32 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_tmp4, frame.slot_2c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_tmp4, frame.slot_2c))[1] + 1;
  }
  FUN_0010678c(frame.slot_30 + 0x144, value2, gen_str_0049d6dc, 0, object4, &frame.slot_30);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_tmp4, frame.slot_2c);
  if ((GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_tmp4, frame.slot_2c) != 0) && ((record_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_tmp4, frame.slot_2c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_tmp4, frame.slot_2c))[1], (void *) (((void *) record_ptr) + (-1))), record_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_00102a44_1, GT_LOAD_P(Vtable_00102a44_obj2, ((LocalView_p2r9s_b04_00_00102a44_obj2 *) GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_tmp4, frame.slot_2c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_tmp4, frame.slot_2c));
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b04_00_00102a44_tmp4, object_ptr->ptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (void *) (((void *) record_ptr) + (-1)));
    if (record_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_00102a44_1, GT_LOAD_P(Vtable_00102a44_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  return;
}
