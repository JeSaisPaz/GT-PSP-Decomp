/* GT PSP EBOOT 0x003e076c - leaf helper */
#include "p2r9g_b15_00.h"
Arg0Object_69466a *p2r9g_p2r9g_b15_00_003e076c(Arg0Object_69466a *object, Arg1Object_e7597a *object2, u32 value3, u32 value4)
{
  Frame_003e076c frame;
  void *cursor;
  LocalView_p2r9g_b15_00_003e076c_ptr *object_ptr;
  s32 *aux_ptr;
  void *scan_ptr;
  LocalView_p2r9g_b15_00_003e076c_tmp3 *item_ptr;
  LocalView_p2r9g_b15_00_003e076c_ptr3 *node_ptr;
  void *temp_ptr;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, object2->ptr_0);
  if (item_ptr == 0)
  {
    frame.slot_28 = 0;
    GT_STORE_P(frame.slot_24 , 0);
  }
  else
  {
    FUN_1eba_00330888(((void *) item_ptr) + 0x6c);
    cursor = (void *) FUN_00328b18(((void *) item_ptr) + 8, value3, value4);
    FUN_00330b24(((void *) item_ptr) + 0x6c);
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_ptr3, object2->ptr_4);
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, object2->ptr_0);
    if (node_ptr != 0)
    {
      GT_STORE_P(node_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, node_ptr->ptr_4) + 1));
      aux_ptr = (void *) (&node_ptr->ptr_4);
      *aux_ptr = (*aux_ptr) + 1;
      *aux_ptr = (*aux_ptr) + 1;
    }
    frame.slot_28 = (s32) ((__INTPTR_TYPE__) cursor);
    GT_STORE_P(frame.slot_24 , (void *) FUN_0035e344(0x18));
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_24))[1], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_24)->ptr_0 , (void *) gen_tbl_004bef90);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_24))[2], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_24))[3], (void *) cursor);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_24))[4], (void *) ((void *) item_ptr));
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_24))[5], (void *) ((void *) node_ptr));
    if (node_ptr != 0)
    {
      GT_STORE_P(node_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, node_ptr->ptr_4) + 1));
      scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, node_ptr->ptr_4);
      GT_STORE_P(node_ptr->ptr_4 , (void *) (scan_ptr + (-1)));
      if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003e076c_2, GT_LOAD_P(Vtable_003e076c_ptr3, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
        scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, node_ptr->ptr_8);
        GT_STORE_P(node_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
        if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003e076c_2, GT_LOAD_P(Vtable_003e076c_ptr3, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
        }
      }
    }
    if (GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_24) == 0)
    {
      temp_ptr = ((void *) item_ptr) + 0x6c;
      FUN_1eba_00330888(temp_ptr);
      FUN_00328e7c(((void *) item_ptr) + 8, cursor);
      scan_ptr = (void *) FUN_003291a8((LocalView_p2r9g_b15_00_003e076c_tmp3 *) (((u8 *) item_ptr) + 8));
      if (scan_ptr == GT_LOAD_P(void, item_ptr->voidptr_68))
      {
        FUN_00330ca0(temp_ptr);
      }
      FUN_b73d_00330b24(temp_ptr);
    }
    if ((node_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (LocalView_p2r9g_b15_00_003e076c_tmp3 *) (((u8 *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_003e076c_2, GT_LOAD_P(Vtable_003e076c_ptr3, node_ptr->ptr_0)->ptr_8)(node_ptr, cursor);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , (LocalView_p2r9g_b15_00_003e076c_tmp3 *) (((u8 *) item_ptr) + (-1)));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003e076c_2, GT_LOAD_P(Vtable_003e076c_ptr3, node_ptr->ptr_0)->ptr_c)(node_ptr, cursor);
      }
    }
    FUN_0038a380(&frame.slot_24, cursor, cursor);
    if (node_ptr != 0)
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, node_ptr->ptr_4);
      GT_STORE_P(node_ptr->ptr_4 , (LocalView_p2r9g_b15_00_003e076c_tmp3 *) (((u8 *) item_ptr) + (-1)));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003e076c_2, GT_LOAD_P(Vtable_003e076c_ptr3, node_ptr->ptr_0)->ptr_8)(node_ptr, &frame.slot_28);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, node_ptr->ptr_8);
        GT_STORE_P(node_ptr->ptr_8 , (LocalView_p2r9g_b15_00_003e076c_tmp3 *) (((u8 *) item_ptr) + (-1)));
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003e076c_2, GT_LOAD_P(Vtable_003e076c_ptr3, node_ptr->ptr_0)->ptr_c)(node_ptr, &frame.slot_28);
        }
      }
    }
  }
  FUN_003e03b0(frame.slot_30, &frame.slot_28);
  item_ptr = (void *) FUN_0035e344(0xa0);
  FUN_003e05c4(item_ptr, frame.slot_30, value3, 0);
  GT_STORE_P(object->ptr_0 , (void *) item_ptr);
  object_ptr = (void *) FUN_0035e344(0x10);
  object_ptr->u32_4 = 1;
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004c2928);
  object_ptr->u32_8 = 1;
  GT_STORE_P(object_ptr->ptr_c , (void *) item_ptr);
  GT_STORE_P(object->ptr_4 , (void *) object_ptr);
  if ((object_ptr == 0) && (item_ptr != 0))
  {
    FUN_003e027c((LocalView_p2r9g_b15_00_003e076c_tmp3 *) (((u8 *) item_ptr) + 0x98), item_ptr);
    thunk_FUN_003306b4((LocalView_p2r9g_b15_00_003e076c_tmp3 *) (((u8 *) item_ptr) + 0x6c));
    FUN_003283bc((LocalView_p2r9g_b15_00_003e076c_tmp3 *) (((u8 *) item_ptr) + 8));
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_ptr3, item_ptr->ptr_4);
    if ((node_ptr != 0) && ((cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (void *) (cursor + (-1))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_003e076c_2, GT_LOAD_P(Vtable_003e076c_ptr3, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_003e076c_2, GT_LOAD_P(Vtable_003e076c_ptr3, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
      }
    }
    FUN_00360654(item_ptr);
  }
  FUN_0038a380((Arg0Object_69466a *) (((u8 *) object) + 4), item_ptr, item_ptr);
  if ((GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_2c) != 0) && ((item_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_2c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_2c))[1], (void *) ((void *) (((u8 *) item_ptr) + (-1)))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_003e076c_1, GT_LOAD_P(Vtable_003e076c_obj1, ((LocalView_p2r9g_b15_00_003e076c_obj1 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_2c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_2c));
    item_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_2c))[2]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_2c))[2], (void *) ((void *) ((void *) (((void *) item_ptr) + (-1)))));
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003e076c_1, GT_LOAD_P(Vtable_003e076c_obj1, ((LocalView_p2r9g_b15_00_003e076c_obj1 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_2c))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_2c));
    }
  }
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_24);
  if ((GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_24) != 0) && ((item_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_24))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_24))[1], (void *) ((void *) ((void *) (((void *) item_ptr) + (-1))))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_003e076c_1, GT_LOAD_P(Vtable_003e076c_obj2, ((LocalView_p2r9g_b15_00_003e076c_obj2 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_24))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, frame.slot_24));
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003e076c_tmp3, node_ptr->ptr_8);
    GT_STORE_P(node_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_003e076c_2, GT_LOAD_P(Vtable_003e076c_ptr3, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
    }
  }
  return object;
}
