/* GT PSP EBOOT 0x0010b1c0 - leaf helper */
#include "p2r9g_b04_00.h"
u32 p2r9g_p2r9g_b04_00_0010b1c0(Arg0Object_9bbca5 *object, u32 value2, u32 value3)
{
  Frame_0010b1c0 frame;
  LocalView_p2r9g_b04_00_0010b1c0_ptr *object_ptr;
  LocalView_p2r9g_b04_00_0010b1c0_tmp *item_ptr;
  void *aux_ptr;
  void *cursor;
  LocalView_p2r9g_b04_00_0010b1c0_ptr2 *node_ptr;
  LocalView_p2r9g_b04_00_0010b1c0_ptr3 *record_ptr;
  LocalView_p2r9g_b04_00_0010b1c0_ptr4 *owner_ptr;
  void *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  FUN_0030ac60(frame.slot_70, value2);
  object_ptr = (void *) frame.slot_b8;
  record_ptr = (void *) frame.slot_70;
  do
  {
    node_ptr = (void *) record_ptr;
    owner_ptr = (void *) object_ptr;
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, node_ptr->ptr_4);
    call_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_8);
    data_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_c);
    owner_ptr->s32_0 = node_ptr->s32_0;
    record_ptr = ((void *) node_ptr) + 0x10;
    GT_STORE_P(owner_ptr->ptr_4 , (void *) item_ptr);
    GT_STORE_P(owner_ptr->ptr_8 , (void *) call_ptr);
    GT_STORE_P(owner_ptr->ptr_c , (void *) data_ptr);
    object_ptr = (void *) (&owner_ptr->ptr_10);
  }
  while (((void *) record_ptr) != ((s32 *) (((u8 *) frame.slot_70) + 48)));
  item_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
  call_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_14);
  owner_ptr->s32_18 = node_ptr->s32_18;
  GT_STORE_P(owner_ptr->ptr_10 , (void *) item_ptr);
  GT_STORE_P(owner_ptr->ptr_14 , (void *) call_ptr);
  if (GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_ptr, frame.slot_b8[0]) != 0)
  {
    return 0;
  }
  object_ptr = (void *) FUN_0015e4ec(value3);
  item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
  if (item_ptr == 0)
  {
    frame.slot_c0 = 0;
    GT_STORE_P(frame.slot_bc , 0);
  }
  else
  {
    FUN_00330888(((void *) item_ptr) + 0x6c);
    call_ptr = (void *) FUN_00328b18(((void *) item_ptr) + 8, GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_ptr, frame.slot_b8[4]), 0x80);
    FUN_00330b24(((void *) item_ptr) + 0x6c);
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_ptr3, object_ptr->ptr_4);
    item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    if (record_ptr != 0)
    {
      GT_STORE_P(record_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, record_ptr->ptr_4) + 1));
      object_ptr = (void *) (&record_ptr->ptr_4);
      object_ptr->s32_0 = object_ptr->s32_0 + 1;
      object_ptr->s32_0 = object_ptr->s32_0 + 1;
    }
    frame.slot_c0 = (s32) ((__INTPTR_TYPE__) call_ptr);
    GT_STORE_P(frame.slot_bc , (void *) FUN_0035e344(0x18));
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc))[1], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc)->ptr_0 , (void *) gen_tbl_004bef90);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc))[2], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc))[3], (void *) call_ptr);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc))[4], (void *) ((void *) item_ptr));
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc))[5], (void *) ((void *) record_ptr));
    if (record_ptr != 0)
    {
      GT_STORE_P(record_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, record_ptr->ptr_4) + 1));
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, record_ptr->ptr_4);
      GT_STORE_P(record_ptr->ptr_4 , (void *) (cursor + (-1)));
      if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_0010b1c0_2, GT_LOAD_P(Vtable_0010b1c0_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, record_ptr->ptr_8);
        GT_STORE_P(record_ptr->ptr_8 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_0010b1c0_2, GT_LOAD_P(Vtable_0010b1c0_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
        }
      }
    }
    if (GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc) == 0)
    {
      temp_ptr = (LocalView_p2r9g_b04_00_0010b1c0_tmp *) (((u8 *) item_ptr) + 0x6c);
      FUN_00330888(temp_ptr);
      FUN_00328e7c((LocalView_p2r9g_b04_00_0010b1c0_tmp *) (((u8 *) item_ptr) + 8), call_ptr);
      data_ptr = (void *) FUN_003291a8((LocalView_p2r9g_b04_00_0010b1c0_tmp *) (((u8 *) item_ptr) + 8));
      if (data_ptr == GT_LOAD_P(void, item_ptr->voidptr_68))
      {
        FUN_00330ca0(temp_ptr);
      }
      FUN_b73d_00330b24(temp_ptr);
    }
    if ((record_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (LocalView_p2r9g_b04_00_0010b1c0_tmp *) (((u8 *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_0010b1c0_2, GT_LOAD_P(Vtable_0010b1c0_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr, call_ptr);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, record_ptr->ptr_8);
      GT_STORE_P(record_ptr->ptr_8 , (LocalView_p2r9g_b04_00_0010b1c0_tmp *) (((u8 *) item_ptr) + (-1)));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_0010b1c0_2, GT_LOAD_P(Vtable_0010b1c0_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr, call_ptr);
      }
    }
    FUN_0038a380(&frame.slot_bc, call_ptr, call_ptr);
    if ((record_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , (LocalView_p2r9g_b04_00_0010b1c0_tmp *) (((u8 *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_0010b1c0_2, GT_LOAD_P(Vtable_0010b1c0_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, record_ptr->ptr_8);
      GT_STORE_P(record_ptr->ptr_8 , (LocalView_p2r9g_b04_00_0010b1c0_tmp *) (((u8 *) item_ptr) + (-1)));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_0010b1c0_2, GT_LOAD_P(Vtable_0010b1c0_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
      }
    }
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc);
  object->s32_0 = frame.slot_c0;
  record_ptr = (LocalView_p2r9g_b04_00_0010b1c0_ptr3 *) (((u8 *) object) + 4);
  if (GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc) != GT_LOAD_P(void, object->voidptr_4))
  {
    if (GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc) == 0)
    {
      owner_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
    }
    else
    {
      ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc))[1] + 1;
      owner_ptr = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
    }
    if (owner_ptr == 0)
    {
      label_1:
      GT_STORE_P(record_ptr->ptr_0 , (Vtable_0010b1c0_ptr3 *) object_ptr);

    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, owner_ptr->ptr_4);
      GT_STORE_P(owner_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_0010b1c0_1, GT_LOAD_P(Vtable_0010b1c0_ptr4, owner_ptr->ptr_0)->ptr_8)(owner_ptr);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, owner_ptr->ptr_8);
        GT_STORE_P(owner_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_0010b1c0_1, GT_LOAD_P(Vtable_0010b1c0_ptr4, owner_ptr->ptr_0)->ptr_c)(owner_ptr);
          goto label_1;
        }
        GT_STORE_P(record_ptr->ptr_0 , (Vtable_0010b1c0_ptr3 *) object_ptr);
      }
      else
      {
        GT_STORE_P(record_ptr->ptr_0 , (Vtable_0010b1c0_ptr3 *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc));
      }
    }
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc);
  if (GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc) != 0)
  {
    item_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc))[1]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc))[1], (void *) ((void *) ((void *) (((u8 *) item_ptr) + (-1)))));
    if (item_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      frame.slot_c8 = object->s32_0;
      goto label_2;
    }
    GT_LOAD_FN(Vcall_0010b1c0_1, GT_LOAD_P(Vtable_0010b1c0_obj1, ((LocalView_p2r9g_b04_00_0010b1c0_obj1 *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, frame.slot_bc));
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_tmp, object_ptr->ptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (void *) (((u8 *) item_ptr) + (-1)));
    if (item_ptr != ((void *) ((__INTPTR_TYPE__) 1)))
    {
      frame.slot_c8 = object->s32_0;
      goto label_2;
    }
    GT_LOAD_FN(Vcall_0010b1c0_1, GT_LOAD_P(Vtable_0010b1c0_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
  }
  frame.slot_c8 = object->s32_0;
  label_2:
  if (frame.slot_c8 == 0)
  {
    return 0;
  }

  GT_STORE_P(frame.slot_d0 , (void *) ((GenCode ) ((__INTPTR_TYPE__) gen_func_0010af6c)));
  GT_STORE_P(frame.slot_c4 , (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010b1c0_ptr, frame.slot_b8[4]));
  GT_STORE_P(frame.slot_cc , (void *) object);
  FUN_002bcc38(value2, &frame.slot_c8, &frame.slot_d0, 1);
  FUN_002bcb50();
  return 1;
}
