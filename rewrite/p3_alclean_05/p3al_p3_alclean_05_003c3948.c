/* GT PSP EBOOT 0x003c3948 - leaf helper */
#include "p3_alclean_05.h"
Arg0Object_897ea6 *p3al_p3_alclean_05_003c3948(Arg0Object_897ea6 *object, Arg1Object_70eac3 *object2, Arg2Object_ae1ca7 *object3, u32 value4, u32 value5)
{
  Frame_003c3948 frame;
  LocalView_p3_alclean_05_003c3948_ptr *object_ptr;
  void *cursor;
  u32 *aux_ptr;
  u32 state;
  LocalView_p3_alclean_05_003c3948_ptr3 *item_ptr;
  void *temp_ptr;
  u32 status;
  u32 *call_ptr;
  LocalView_p3_alclean_05_003c3948_ptr5 *node_ptr;
  LocalView_p3_alclean_05_003c3948_tmp5 *record_ptr;
  void *data_ptr;
  LocalView_p3_alclean_05_003c3948_ptr6 *owner_ptr;
  LocalView_p3_alclean_05_003c3948_tmp7 *target_ptr;
  (void) value4;
  if (object2->s32_0 == 0)
  {
    GT_STORE_P(object->ptr_0 , 0);
    object->s32_4 = 0;
    return object;
  }
  FUN_a7cb_00330888(object2->s32_0 + 0x6c);
  target_ptr = GT_LOAD_P(void, object2->voidptr_0);
  object_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003c3948_ptr, target_ptr->ptr_98);
  call_ptr = (void *) (&target_ptr->ptr_98);
  owner_ptr = (void *) call_ptr;
  if (((void *) object_ptr) != call_ptr)
  {
    record_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp5, object3->ptr_0);
    do
    {
      status = *((u32 *) (GT_LOAD_P(u8, object_ptr->ptr_8) + (-0xc)));
      frame.slot_4c = status;
      state = *((u32 *) (((void *) record_ptr) + (-12)));
      frame.slot_48 = state;
      aux_ptr = &frame.slot_48;
      if (status <= state)
      {
        aux_ptr = &frame.slot_4c;
      }
      cursor = FUN_2412_00332170(GT_LOAD_P(u8, object_ptr->ptr_8), record_ptr, *aux_ptr);
      if (cursor == 0)
      {
        owner_ptr = (void *) object_ptr;
        if (status == state)
          break;
        object_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003c3948_ptr, object_ptr->ptr_0);
      }
      else
      {
        object_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003c3948_ptr, object_ptr->ptr_0);
      }
      owner_ptr = (void *) object_ptr;
    }
    while (((void *) call_ptr) != object_ptr);
  }
  if (((void *) (&target_ptr->ptr_98)) == owner_ptr)
  {
    GT_STORE_P(object->ptr_0 , 0);
    object->s32_4 = 0;
    goto label_1;
  }
  FUN_00330888(((void *) target_ptr) + 0x6c);
  record_ptr = FUN_c9b8_00328b18(&target_ptr->u32_8, 0x124, value5);
  FUN_00330b24(((void *) target_ptr) + 0x6c);
  if (record_ptr == 0)
  {
    GT_STORE_P(object->ptr_0 , 0);
    object->s32_4 = 0;
    FUN_003bbf7c(target_ptr, owner_ptr);
    goto label_1;
  }
  record_ptr->u32_48 = 0;
  target_ptr = (LocalView_p3_alclean_05_003c3948_tmp7 *) (((u8 *) record_ptr) + 0xc0);
  cursor = (void *) 4;
  record_ptr->u32_58 = 0;
  record_ptr->u32_68 = 0;
  record_ptr->u32_78 = 0;
  record_ptr->u32_88 = 0;
  record_ptr->u32_98 = 0;
  record_ptr->u32_a8 = 0;
  record_ptr->u32_b8 = 0;
  do
  {
    cursor = cursor + (-1);
    target_ptr->u32_8 = 0;
    target_ptr = (LocalView_p3_alclean_05_003c3948_tmp7 *) (((u8 *) target_ptr) + 0x10);
  }
  while (cursor != ((void *) ((__INTPTR_TYPE__) (-1))));
  record_ptr->u32_110 = 0;
  record_ptr->u32_114 = 0;
  record_ptr->u32_118 = 0;
  record_ptr->u32_11c = 0;
  record_ptr->u32_120 = 0;
  node_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003c3948_ptr5, object2->ptr_4);
  target_ptr = GT_LOAD_P(void, object2->voidptr_0);
  if (node_ptr != 0)
  {
    GT_STORE_P(node_ptr->ptr_4 , (void *) (GT_LOAD_P(void, node_ptr->ptr_4) + 1));
    item_ptr = (LocalView_p3_alclean_05_003c3948_ptr3 *) (((u8 *) node_ptr) + 4);
    item_ptr->s32_0 = item_ptr->s32_0 + 1;
    item_ptr->s32_0 = item_ptr->s32_0 + 1;
  }
  GT_STORE_P(frame.slot_44 , record_ptr);
  GT_STORE_P(frame.slot_40[0] , FUN_0035e344(0x18));
  ((u32 *) GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]))[1] = 1;
  GT_STORE_P(GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0])->ptr_0 , (void *) gen_tbl_004c1258);
  ((u32 *) GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]))[2] = 1;
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]))[3], (void *) ((void *) record_ptr));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]))[4], (void *) ((void *) target_ptr));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]))[5], (void *) ((void *) node_ptr));
  if (node_ptr != 0)
  {
    GT_STORE_P(node_ptr->ptr_4 , (void *) (GT_LOAD_P(void, node_ptr->ptr_4) + 1));
    cursor = GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, node_ptr->ptr_4);
    GT_STORE_P(node_ptr->ptr_4 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003c3948_2, GT_LOAD_P(Vtable_003c3948_ptr5, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
      cursor = GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003c3948_2, GT_LOAD_P(Vtable_003c3948_ptr5, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
      }
    }
  }
  if (GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]) == 0)
  {
    if (record_ptr->s32_110 != 0)
    {
      FUN_00101a94(record_ptr, 0);
    }
    FUN_003bc750(record_ptr->u32_118, record_ptr->u32_11c, frame.slot_50);
    if (record_ptr->s32_118 == 0)
    {
      item_ptr = GT_LOAD_P(void, record_ptr->voidptr_114);
    }
    else
    {
      FUN_af41_00331254(record_ptr->s32_118);
      item_ptr = GT_LOAD_P(void, record_ptr->voidptr_114);
    }
    if ((item_ptr != 0) && ((cursor = GT_LOAD_P(void, item_ptr->voidptr_4), GT_STORE_P(item_ptr->ptr_4 , cursor + (-1)), cursor == ((void *) 1))))
    {
      GT_LOAD_FN(Vcall_003c3948_1, GT_LOAD_P(Vtable_003c3948_ptr3, item_ptr->ptr_0)->ptr_8)(item_ptr);
      cursor = GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, item_ptr->ptr_8);
      GT_STORE_P(item_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003c3948_1, GT_LOAD_P(Vtable_003c3948_ptr3, item_ptr->ptr_0)->ptr_c)(item_ptr);
      }
    }
    data_ptr = (LocalView_p3_alclean_05_003c3948_tmp7 *) (((u8 *) target_ptr) + 0x6c);
    temp_ptr = (LocalView_p3_alclean_05_003c3948_tmp7 *) (((u8 *) target_ptr) + 8);
    FUN_00330888(data_ptr);
    FUN_00328e7c(temp_ptr, record_ptr);
    cursor = FUN_003291a8(temp_ptr);
    if (cursor == GT_LOAD_P(void, target_ptr->voidptr_68))
    {
      FUN_00330ca0(data_ptr);
    }
    FUN_b73d_00330b24(data_ptr);
    FUN_003baa18((LocalView_p3_alclean_05_003c3948_tmp7 *) (((u8 *) target_ptr) + 0x98), temp_ptr);
  }
  if ((node_ptr != 0) && ((target_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (LocalView_p3_alclean_05_003c3948_tmp7 *) (((u8 *) target_ptr) + (-1))), target_ptr == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_003c3948_2, GT_LOAD_P(Vtable_003c3948_ptr5, node_ptr->ptr_0)->ptr_8)(node_ptr, record_ptr);
    target_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, node_ptr->ptr_8);
    GT_STORE_P(node_ptr->ptr_8 , (LocalView_p3_alclean_05_003c3948_tmp7 *) (((u8 *) target_ptr) + (-1)));
    if (target_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003c3948_2, GT_LOAD_P(Vtable_003c3948_ptr5, node_ptr->ptr_0)->ptr_c)(node_ptr, record_ptr);
    }
  }
  FUN_0038a380(frame.slot_40, record_ptr, record_ptr);
  if ((node_ptr != 0) && ((target_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (LocalView_p3_alclean_05_003c3948_tmp7 *) (((u8 *) target_ptr) + (-1))), target_ptr == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_003c3948_2, GT_LOAD_P(Vtable_003c3948_ptr5, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
    target_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, node_ptr->ptr_8);
    GT_STORE_P(node_ptr->ptr_8 , ((void *) target_ptr) + (-1));
    if (target_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003c3948_2, GT_LOAD_P(Vtable_003c3948_ptr5, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
    }
  }
  node_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]);
  GT_STORE_P(owner_ptr->ptr_c , GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp5, frame.slot_44));
  owner_ptr = ((void *) owner_ptr) + 0x10;
  if (GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]) != 0)
  {
    ((u32 *) GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]))[2] = ((u32 *) GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]))[2] + 1;
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_05_003c3948_ptr5, owner_ptr->ptr_0);
  if (item_ptr == 0)
  {
    label_2:
    GT_STORE_P(owner_ptr->ptr_0 , node_ptr);

  }
  else
  {
    target_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, item_ptr->ptr_8);
    GT_STORE_P(item_ptr->ptr_8 , ((void *) target_ptr) + (-1));
    if (target_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003c3948_1, GT_LOAD_P(Vtable_003c3948_ptr3, item_ptr->ptr_0)->ptr_c)(item_ptr);
      goto label_2;
    }
    GT_STORE_P(owner_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]));
  }
  node_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]);
  GT_STORE_P(object->ptr_0 , GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp5, frame.slot_44));
  GT_STORE_P(object->ptr_4 , (void *) GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]));
  if (GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]) != 0)
  {
    ((u32 *) GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]))[1] = ((u32 *) GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]))[1] + 1;
    if ((GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]) != 0) && ((target_ptr = (LocalView_p3_alclean_05_003c3948_tmp7 *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]))[1], (void *) ((void *) (((void *) target_ptr) + (-1)))), target_ptr == ((void *) 1))))
    {
      GT_LOAD_FN(Vcall_003c3948_1, GT_LOAD_P(Vtable_003c3948_obj1, ((LocalView_p3_alclean_05_003c3948_obj1 *) GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, frame.slot_40[0]));
      target_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003c3948_tmp7, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , ((void *) target_ptr) + (-1));
      if (target_ptr == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003c3948_2, GT_LOAD_P(Vtable_003c3948_ptr5, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
      }
    }
  }
  label_1:
  FUN_003b8fa0(object2);

  return object;
}
