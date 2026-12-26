/* GT PSP EBOOT 0x003c328c - leaf helper */
#include "p2r9g_b15_00.h"
Arg0Object_e1e4df *p2r9g_p2r9g_b15_00_003c328c(Arg0Object_e1e4df *object, s32 *object2, Arg2Object_9eba0d *object3, s32 value4, u32 value5)
{
  Frame_003c328c frame;
  LocalView_p2r9g_b15_00_003c328c_ptr *object_ptr;
  u32 *aux_ptr;
  void *cursor;
  LocalView_p2r9g_b15_00_003c328c_ptr3 *item_ptr;
  u32 state;
  void *temp_ptr;
  u32 status;
  LocalView_p2r9g_b15_00_003c328c_ptr4 *node_ptr;
  u32 *call_ptr;
  void *data_ptr;
  LocalView_p2r9g_b15_00_003c328c_ptr6 *record_ptr;
  LocalView_p2r9g_b15_00_003c328c_tmp6 *owner_ptr;
  void *work_ptr;
  if ((*object2) == 0)
  {
    object->s32_0 = 0;
    object->s32_4 = 0;
    return object;
  }
  GT_STORE_P(frame.slot_40 , (void *) object2);
  FUN_00330888((*object2) + 0x6c);
  owner_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_40)->voidptr_0);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_ptr, owner_ptr->ptr_98);
  call_ptr = (void *) (&owner_ptr->ptr_98);
  record_ptr = (void *) call_ptr;
  if (((void *) object_ptr) != call_ptr)
  {
    data_ptr = (void *) GT_LOAD_P(void, object3->voidptr_0);
    do
    {
      status = *((u32 *) (GT_LOAD_P(u8, object_ptr->ptr_8) + (-0xc)));
      frame.slot_50 = status;
      state = *((u32 *) (((u8 *) data_ptr) + (-0xc)));
      frame.slot_4c = state;
      aux_ptr = &frame.slot_4c;
      if (status <= state)
      {
        aux_ptr = &frame.slot_50;
      }
      cursor = gt_ptr_from_u32((u32) FUN_00332170(GT_LOAD_P(u8, object_ptr->ptr_8), data_ptr, *aux_ptr));
      if (cursor == 0)
      {
        record_ptr = (void *) object_ptr;
        if (status == state)
          break;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_ptr, object_ptr->ptr_0);
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_ptr, object_ptr->ptr_0);
      }
      record_ptr = (void *) object_ptr;
    }
    while (((void *) call_ptr) != object_ptr);
  }
  if (((void *) (&owner_ptr->ptr_98)) == record_ptr)
  {
    object->s32_0 = 0;
  }
  else
  {
    if (value4 != 0)
    {
      FUN_1eba_00330888(((void *) owner_ptr) + 0x6c);
      data_ptr = (void *) FUN_00328b18(((void *) owner_ptr) + 8, value4, value5);
      FUN_00330b24(((void *) owner_ptr) + 0x6c);
      node_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_40))[1]);
      owner_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_40)->voidptr_0);
      if (node_ptr != 0)
      {
        GT_STORE_P(node_ptr->ptr_4 , (void *) (GT_LOAD_P(void, node_ptr->ptr_4) + 1));
        item_ptr = (void *) (&node_ptr->ptr_4);
        item_ptr->s32_0 = item_ptr->s32_0 + 1;
        item_ptr->s32_0 = item_ptr->s32_0 + 1;
      }
      GT_STORE_P(frame.slot_48 , (void *) data_ptr);
      GT_STORE_P(frame.slot_44 , (void *) FUN_0035e344(0x18));
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44))[1], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
      GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44)->ptr_0 , (void *) gen_tbl_004c12b8);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44))[2], (void *) ((void *) ((__INTPTR_TYPE__) 1)));
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44))[3], (void *) data_ptr);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44))[4], (void *) ((void *) owner_ptr));
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44))[5], (void *) ((void *) node_ptr));
      if (node_ptr != 0)
      {
        GT_STORE_P(node_ptr->ptr_4 , (void *) (GT_LOAD_P(void, node_ptr->ptr_4) + 1));
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, node_ptr->ptr_4);
        GT_STORE_P(node_ptr->ptr_4 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003c328c_2, GT_LOAD_P(Vtable_003c328c_ptr4, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
          cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, node_ptr->ptr_8);
          GT_STORE_P(node_ptr->ptr_8 , (void *) (cursor + (-1)));
          if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003c328c_2, GT_LOAD_P(Vtable_003c328c_ptr4, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
          }
        }
      }
      if (GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44) == 0)
      {
        work_ptr = (LocalView_p2r9g_b15_00_003c328c_tmp6 *) (((u8 *) owner_ptr) + 0x6c);
        temp_ptr = (LocalView_p2r9g_b15_00_003c328c_tmp6 *) (((u8 *) owner_ptr) + 8);
        FUN_1eba_00330888(work_ptr);
        FUN_00328e7c(temp_ptr, data_ptr);
        cursor = (void *) FUN_003291a8(temp_ptr);
        if (cursor == GT_LOAD_P(void, owner_ptr->voidptr_68))
        {
          FUN_00330ca0(work_ptr);
        }
        FUN_b73d_00330b24(work_ptr);
        FUN_003baa18((LocalView_p2r9g_b15_00_003c328c_tmp6 *) (((u8 *) owner_ptr) + 0x98), temp_ptr);
      }
      if ((node_ptr != 0) && ((owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (LocalView_p2r9g_b15_00_003c328c_tmp6 *) (((u8 *) owner_ptr) + (-1))), owner_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_003c328c_2, GT_LOAD_P(Vtable_003c328c_ptr4, node_ptr->ptr_0)->ptr_8)(node_ptr, data_ptr);
        owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, node_ptr->ptr_8);
        GT_STORE_P(node_ptr->ptr_8 , (LocalView_p2r9g_b15_00_003c328c_tmp6 *) (((u8 *) owner_ptr) + (-1)));
        if (owner_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003c328c_2, GT_LOAD_P(Vtable_003c328c_ptr4, node_ptr->ptr_0)->ptr_c)(node_ptr, data_ptr);
        }
      }
      FUN_0038a380(&frame.slot_44, data_ptr, data_ptr);
      if ((node_ptr != 0) && ((owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (LocalView_p2r9g_b15_00_003c328c_tmp6 *) (((u8 *) owner_ptr) + (-1))), owner_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_003c328c_2, GT_LOAD_P(Vtable_003c328c_ptr4, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
        owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, node_ptr->ptr_8);
        GT_STORE_P(node_ptr->ptr_8 , (LocalView_p2r9g_b15_00_003c328c_tmp6 *) (((u8 *) owner_ptr) + (-1)));
        if (owner_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003c328c_2, GT_LOAD_P(Vtable_003c328c_ptr4, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
        }
      }
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44);
      GT_STORE_P(record_ptr->ptr_c , (void *) GT_LOAD_P(void, frame.slot_48));
      record_ptr = (LocalView_p2r9g_b15_00_003c328c_ptr6 *) (((u8 *) record_ptr) + 16);
      if (GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44) != 0)
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44))[2] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44))[2] + 1;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_ptr4, record_ptr->ptr_0);
      if (item_ptr == 0)
      {
        label_1:
        GT_STORE_P(record_ptr->ptr_0 , (void *) node_ptr);

      }
      else
      {
        owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, item_ptr->ptr_8);
        GT_STORE_P(item_ptr->ptr_8 , (void *) (((void *) owner_ptr) + (-1)));
        if (owner_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_003c328c_3, GT_LOAD_P(Vtable_003c328c_ptr3, item_ptr->ptr_0)->ptr_c)(item_ptr);
          goto label_1;
        }
        GT_STORE_P(record_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44));
      }
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44);
      GT_STORE_P(object->ptr_0 , (void *) GT_LOAD_P(void, frame.slot_48));
      GT_STORE_P(object->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44));
      if (GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44) != 0)
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44))[1] + 1;
        if ((GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44) != 0) && ((owner_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44))[1], (void *) ((void *) ((void *) (((void *) owner_ptr) + (-1))))), owner_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
        {
          GT_LOAD_FN(Vcall_003c328c_1, GT_LOAD_P(Vtable_003c328c_obj1, ((LocalView_p2r9g_b15_00_003c328c_obj1 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_44));
          owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, node_ptr->ptr_8);
          GT_STORE_P(node_ptr->ptr_8 , (void *) (((void *) owner_ptr) + (-1)));
          if (owner_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_003c328c_2, GT_LOAD_P(Vtable_003c328c_ptr4, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
          }
        }
      }
      goto label_2;
    }
    FUN_003bbe68(((void *) owner_ptr) + 0x98, record_ptr);
    object->s32_0 = 0;
  }
  object->s32_4 = 0;
  label_2:
  FUN_003b8fa0(GT_LOAD_P(LocalView_p2r9g_b15_00_003c328c_tmp6, frame.slot_40));

  return object;
}
