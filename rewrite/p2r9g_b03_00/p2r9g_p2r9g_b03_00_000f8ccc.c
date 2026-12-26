/* GT PSP EBOOT 0x000f8ccc - leaf helper */
#include "p2r9g_b03_00.h"
void p2r9g_p2r9g_b03_00_000f8ccc(Arg0Object_ec3dbb *value, void *value2, void *value3)
{
  Frame_000f8ccc frame;
  LocalView_p2r9g_b03_00_000f8ccc_ptr *object_ptr;
  LocalView_p2r9g_b03_00_000f8ccc_ptr2 *item_ptr;
  s32 offset;
  void *aux_ptr;
  LocalView_p2r9g_b03_00_000f8ccc_tmp2 *node_ptr;
  LocalView_p2r9g_b03_00_000f8ccc_ptr4 *record_ptr;
  LocalView_p2r9g_b03_00_000f8ccc_ptr5 *owner_ptr;
  void *cursor;
  u8 *temp_ptr;
  u64 pair;
  void *scan_ptr;
  owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_ptr2, value->ptr_28);
  object_ptr = (void *) FUN_0035e344(0x548);
  fn_str_crs_s_envptr_000f8a30(object_ptr, value2, value3, 1);
  GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) gen_tbl_004c0300));
  GT_STORE_P(frame.slot_4c , (void *) FUN_0035e344(0x10));
  GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_ptr2, frame.slot_4c)->ptr_0 , (Vtable_000f8ccc_ptr2 *) gen_tbl_004c0370);
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_ptr2, frame.slot_4c))[1], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_ptr2, frame.slot_4c))[3], (void *) ((void *) object_ptr));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_ptr2, frame.slot_4c))[2], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
  FUN_0038a380(&frame.slot_4c, object_ptr, object_ptr);
  GT_STORE_P(owner_ptr->ptr_0 , (void *) object_ptr);
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_ptr2, owner_ptr->ptr_4);
  GT_STORE_P(owner_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_ptr2, frame.slot_4c));
  GT_STORE_P(frame.slot_4c , (void *) item_ptr);
  if (item_ptr == 0)
  {
    label_1:
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_ptr2, value->ptr_28);

  }
  else
  {
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_ptr4, item_ptr->ptr_4);
    GT_STORE_P(item_ptr->ptr_4 , (void *) (((void *) node_ptr) + (-1)));
    if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_000f8ccc_2, GT_LOAD_P(Vtable_000f8ccc_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_tmp2, item_ptr->ptr_8);
      GT_STORE_P(item_ptr->ptr_8 , (void *) (((void *) node_ptr) + (-1)));
      if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_000f8ccc_2, GT_LOAD_P(Vtable_000f8ccc_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
        goto label_1;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_ptr2, value->ptr_28);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_ptr2, value->ptr_28);
    }
  }
  node_ptr = (void *) GT_LOAD_P(Vtable_000f8ccc_ptr2, item_ptr->ptr_0);
  frame.slot_44 = gen_data_004864dc;
  GT_STORE_P(frame.slot_48 , (void *) GT_LOAD_P(void, gen_ptr_004864d8));
  pair = FUN_003b808c(&frame.slot_48);
  temp_ptr = (void *) gt_ptr_from_u32((u32) pair);
  aux_ptr = temp_ptr;
  item_ptr = (LocalView_p2r9g_b03_00_000f8ccc_ptr2 *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_ptr2, value->ptr_28))[1]);
  scan_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_ptr2, value->ptr_28)->voidptr_0);
  if (item_ptr != 0)
  {
    GT_STORE_P(item_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, item_ptr->ptr_4) + 1));
  }
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_tmp2, node_ptr->ptr_4);
  if (item_ptr != 0)
  {
    GT_STORE_P(item_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, item_ptr->ptr_4) + 1));
  }
  frame.slot_40 = pair;
  frame.slot_30 = pair;
  FUN_00330888(node_ptr);
  if (node_ptr->s32_2c == 0)
  {
    offset = (s32) (((s64) pair) >> 0x21);
    if ((pair & 0x100000000ULL) == 0)
    {
      record_ptr = scan_ptr + offset;
    }
    else
    {
      record_ptr = scan_ptr + offset;
      aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_tmp2, record_ptr->ptr_0), aux_ptr));
    }
  }
  else
  {
    object_ptr = ((void *) node_ptr) + 0x34;
    if (item_ptr != 0)
    {
      GT_STORE_P(item_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, item_ptr->ptr_4) + 1));
    }
    owner_ptr = (void *) FUN_0035e344(0x14);
    GT_STORE_P(owner_ptr->ptr_0 , (void *) gen_tbl_004c0388);
    GT_STORE_P(owner_ptr->ptr_4 , (void *) scan_ptr);
    GT_STORE_P(owner_ptr->ptr_8 , (void *) item_ptr);
    if (item_ptr != 0)
    {
      GT_STORE_P(item_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, item_ptr->ptr_4) + 1));
    }
    GT_STORE_P(owner_ptr->ptr_c , (void *) temp_ptr);
    *((u32 *) (void *) (((u8 *) owner_ptr) + 0x10)) = (u32) (pair >> 32);
    if (GT_LOAD_P(void, object_ptr->voidptr_0) != owner_ptr)
    {
      if (GT_LOAD_P(void, node_ptr->voidptr_38) == 0)
      {
        GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) owner_ptr));
      }
      else
      {
        GT_LOAD_FN(Vcall_000f8ccc_1, GT_LOAD_P(Vtable_000f8ccc_obj1, ((LocalView_p2r9g_b03_00_000f8ccc_obj1 *) GT_LOAD_P(void, node_ptr->voidptr_38))->ptr_0)->ptr_0)(((LocalView_p2r9g_b03_00_000f8ccc_obj1 *) GT_LOAD_P(void, node_ptr->voidptr_38)), (void *) GT_LOAD_P(void, object_ptr->ptr_0));
        node_ptr->u32_38 = 0;
        object_ptr->u32_0 = 0;
        GT_STORE_P(object_ptr->ptr_0 , (void *) ((void *) owner_ptr));
      }
      if (gen_u8_005721b0 == '\0')
      {
        scan_ptr = (void *) FUN_0036041c(gen_arrs8_005721b0);
        if (scan_ptr != 0)
        {
          GT_STORE_P(gen_ptr_00572448 , (void *) gen_tbl_004c03a0);
          FUN_00360494(gen_arru8_005721b0);
        }
      }
      GT_STORE_P(node_ptr->ptr_38 , (void *) ((void *) gen_arru8_00572448));
    }
    if ((item_ptr == 0) || ((cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_ptr4, item_ptr->ptr_4), GT_STORE_P(item_ptr->ptr_4 , (void *) (cursor + (-1))), cursor != ((void *) ((__INTPTR_TYPE__) 1)))))
      goto label_2;
    GT_LOAD_FN(Vcall_000f8ccc_2, GT_LOAD_P(Vtable_000f8ccc_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_tmp2, item_ptr->ptr_8);
    GT_STORE_P(item_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor != ((void *) ((__INTPTR_TYPE__) 1)))
      goto label_2;
    aux_ptr = (void *) GT_LOAD_FN(Vcall_000f8ccc_2, GT_LOAD_P(Vtable_000f8ccc_ptr2, item_ptr->ptr_0)->ptr_c);
    record_ptr = (void *) item_ptr;
  }
  ((FnPtr_000f8ccc_ptr3_0) aux_ptr)(record_ptr);
  label_2:
  FUN_00330b24(node_ptr);

  record_ptr = (void *) (&item_ptr->ptr_4);
  if (item_ptr != 0)
  {
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_tmp2, record_ptr->ptr_0);
    GT_STORE_P(record_ptr->ptr_0 , (void *) (((void *) node_ptr) + (-1)));
    if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_000f8ccc_2, GT_LOAD_P(Vtable_000f8ccc_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_tmp2, item_ptr->ptr_8);
      GT_STORE_P(item_ptr->ptr_8 , (void *) (((void *) node_ptr) + (-1)));
      if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_000f8ccc_2, GT_LOAD_P(Vtable_000f8ccc_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
      }
    }
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_tmp2, record_ptr->ptr_0);
    GT_STORE_P(record_ptr->ptr_0 , (LocalView_p2r9g_b03_00_000f8ccc_tmp2 *) (((u8 *) node_ptr) + (-1)));
    if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_000f8ccc_2, GT_LOAD_P(Vtable_000f8ccc_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f8ccc_tmp2, item_ptr->ptr_8);
      GT_STORE_P(item_ptr->ptr_8 , (LocalView_p2r9g_b03_00_000f8ccc_tmp2 *) (((u8 *) node_ptr) + (-1)));
      if (node_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_000f8ccc_2, GT_LOAD_P(Vtable_000f8ccc_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
      }
    }
  }
  return;
}
