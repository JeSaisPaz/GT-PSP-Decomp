/* GT PSP EBOOT 0x000f9508 - leaf helper */
#include "p2r9g_b03_00.h"
s64 p2r9g_p2r9g_b03_00_000f9508(Arg0Object_b012f6 *value, void *value2, Arg2Object_f0f3b1 *object3)
{
  Frame_000f9508 frame;
  s32 offset;
  LocalView_p2r9g_b03_00_000f9508_ptr *object_ptr;
  s32 delta;
  void *aux_ptr;
  LocalView_p2r9g_b03_00_000f9508_ptr3 *item_ptr;
  LocalView_p2r9g_b03_00_000f9508_ptr4 *node_ptr;
  LocalView_p2r9g_b03_00_000f9508_ptr5 *record_ptr;
  LocalView_p2r9g_b03_00_000f9508_tmp3 *owner_ptr;
  s64 state;
  u8 *temp_ptr;
  u64 pair;
  offset = FUN_0015e4fc(value2);
  if (offset == 0)
  {
    return 0;
  }
  if (object3 == 0)
  {
    return 0;
  }
  state = GT_LOAD_FN(Vcall_000f9508_2, GT_LOAD_P(Vtable_000f9508_object3, object3->ptr_0)->ptr_38)(object3);
  if (state == (-1))
  {
    return 0;
  }
  object_ptr = (void *) FUN_0035e344(0x548);
  fn_str_crs_s_envptr_684f_000f8a30(object_ptr, value2, object3, 0);
  GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) gen_tbl_004c11a8));
  GT_STORE_P(frame.slot_4c , (void *) FUN_0035e344(0x10));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f9508_ptr5, frame.slot_4c))[1], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
  GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b03_00_000f9508_ptr5, frame.slot_4c)->ptr_0 , (Vtable_000f9508_ptr5 *) gen_tbl_004c11b8);
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f9508_ptr5, frame.slot_4c))[2], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f9508_ptr5, frame.slot_4c))[3], (void *) ((void *) object_ptr));
  FUN_0038a380(&frame.slot_4c, object_ptr, object_ptr);
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f9508_ptr5, value->ptr_14);
  GT_STORE_P(value->ptr_14 , (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f9508_ptr5, frame.slot_4c));
  GT_STORE_P(value->ptr_10 , (void *) ((void *) object_ptr));
  GT_STORE_P(frame.slot_4c , (void *) record_ptr);
  if (record_ptr != 0)
  {
    offset = record_ptr->s32_4;
    record_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_000f9508_3, GT_LOAD_P(Vtable_000f9508_ptr5, record_ptr->ptr_0)->ptr_8)(record_ptr);
      offset = record_ptr->s32_8;
      record_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_000f9508_3, GT_LOAD_P(Vtable_000f9508_ptr5, record_ptr->ptr_0)->ptr_c)(record_ptr);
        object_ptr = (void *) GT_LOAD_P(void, value->voidptr_10);
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(void, value->voidptr_10);
      }
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_10);
    }
  }
  frame.slot_44 = gen_data_004864ec;
  GT_STORE_P(frame.slot_48 , (void *) GT_LOAD_P(void, gen_ptr_004864e8));
  pair = FUN_003b808c(&frame.slot_48);
  temp_ptr = (void *) gt_ptr_from_u32((u32) pair);
  aux_ptr = temp_ptr;
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f9508_ptr5, value->ptr_14);
  offset = value->s32_10;
  if (record_ptr != 0)
  {
    record_ptr->s32_4 = record_ptr->s32_4 + 1;
  }
  owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f9508_tmp3, object_ptr->ptr_4);
  if (record_ptr != 0)
  {
    record_ptr->s32_4 = record_ptr->s32_4 + 1;
  }
  frame.slot_40 = pair;
  frame.slot_30 = pair;
  FUN_00330888(owner_ptr);
  if (owner_ptr->s32_2c == 0)
  {
    delta = (s32) (((s64) pair) >> 0x21);
    if ((pair & 0x100000000ULL) == 0)
    {
      node_ptr = (LocalView_p2r9g_b03_00_000f9508_ptr4 *) ((__INTPTR_TYPE__) (offset + delta));
    }
    else
    {
      node_ptr = (LocalView_p2r9g_b03_00_000f9508_ptr4 *) ((__INTPTR_TYPE__) (offset + delta));
      aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, node_ptr->voidptr_0), aux_ptr));
    }
  }
  else
  {
    object_ptr = ((void *) owner_ptr) + 0x34;
    if (record_ptr != 0)
    {
      record_ptr->s32_4 = record_ptr->s32_4 + 1;
    }
    item_ptr = (void *) FUN_0035e344(0x14);
    GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004c11d0);
    item_ptr->u32_4 = offset;
    GT_STORE_P(item_ptr->ptr_8 , (void *) record_ptr);
    if (record_ptr != 0)
    {
      record_ptr->s32_4 = record_ptr->s32_4 + 1;
    }
    GT_STORE_P(item_ptr->ptr_c , (void *) temp_ptr);
    *((u32 *) (void *) (((u8 *) item_ptr) + 0x10)) = (u32) (pair >> 32);
    if (GT_LOAD_P(void, object_ptr->voidptr_0) != item_ptr)
    {
      if (GT_LOAD_P(void, owner_ptr->voidptr_38) == 0)
      {
        GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) item_ptr));
      }
      else
      {
        GT_LOAD_FN(Vcall_000f9508_1, GT_LOAD_P(Vtable_000f9508_obj1, ((LocalView_p2r9g_b03_00_000f9508_obj1 *) GT_LOAD_P(void, owner_ptr->voidptr_38))->ptr_0)->ptr_0)(((LocalView_p2r9g_b03_00_000f9508_obj1 *) GT_LOAD_P(void, owner_ptr->voidptr_38)), (void *) GT_LOAD_P(void, object_ptr->ptr_0));
        owner_ptr->u32_38 = 0;
        object_ptr->u32_0 = 0;
        GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) item_ptr));
      }
      if (gen_u8_005721b8 == '\0')
      {
        offset = FUN_8ad3_0036041c(gen_arrs8_005721b8);
        if (offset != 0)
        {
          GT_STORE_P(gen_ptr_00572498 , (void *) gen_tbl_004c11e8);
          FUN_00360494(gen_arru8_005721b8);
        }
      }
      GT_STORE_P(owner_ptr->ptr_38 , (void *) ((void *) gen_arru8_00572498));
    }
    if ((record_ptr == 0) || ((offset = record_ptr->s32_4, record_ptr->s32_4 = offset + (-1), offset != 1)))
      goto label_1;
    GT_LOAD_FN(Vcall_000f9508_3, GT_LOAD_P(Vtable_000f9508_ptr5, record_ptr->ptr_0)->ptr_8)(record_ptr);
    offset = record_ptr->s32_8;
    record_ptr->s32_8 = offset + (-1);
    if (offset != 1)
      goto label_1;
    aux_ptr = (void *) GT_LOAD_FN(Vcall_000f9508_3, GT_LOAD_P(Vtable_000f9508_ptr5, record_ptr->ptr_0)->ptr_c);
    node_ptr = (void *) record_ptr;
  }
  ((FnPtr_000f9508_ptr2_0) aux_ptr)(node_ptr);
  label_1:
  FUN_00330b24(owner_ptr);

  node_ptr = (void *) (&record_ptr->s32_4);
  if (record_ptr != 0)
  {
    offset = node_ptr->s32_0;
    node_ptr->s32_0 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_000f9508_3, GT_LOAD_P(Vtable_000f9508_ptr5, record_ptr->ptr_0)->ptr_8)(record_ptr);
      offset = record_ptr->s32_8;
      record_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_000f9508_3, GT_LOAD_P(Vtable_000f9508_ptr5, record_ptr->ptr_0)->ptr_c)(record_ptr);
      }
    }
    offset = node_ptr->s32_0;
    node_ptr->s32_0 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_000f9508_3, GT_LOAD_P(Vtable_000f9508_ptr5, record_ptr->ptr_0)->ptr_8)(record_ptr);
      offset = record_ptr->s32_8;
      record_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_000f9508_3, GT_LOAD_P(Vtable_000f9508_ptr5, record_ptr->ptr_0)->ptr_c)(record_ptr);
      }
    }
  }
  return 1;
}
