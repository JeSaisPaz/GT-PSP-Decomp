/* GT PSP EBOOT 0x003d437c - leaf helper */
#include "p3_alclean_05.h"
Arg0Object_dd5ee2 *p3al_p3_alclean_05_003d437c(Arg0Object_dd5ee2 *object, Arg1Object_98ee4b *object2, void *value3, u32 value4, u32 value5)
{
  Frame_003d437c frame;
  LocalView_p3_alclean_05_003d437c_tmp *object_ptr;
  LocalView_p3_alclean_05_003d437c_ptr *item_ptr;
  void *cursor;
  LocalView_p3_alclean_05_003d437c_ptr2 *node_ptr;
  LocalView_p3_alclean_05_003d437c_ptr3 *record_ptr;
  void *scan_ptr;
  LocalView_p3_alclean_05_003d437c_ptr4 *owner_ptr;
  void *walk_ptr;
  (void) value4;
  if (object2->s32_0 == 0)
  {
    object->u32_0 = 0;
    GT_STORE_P(object->ptr_4 , 0);
    return object;
  }
  FUN_a7cb_00330888(object2->s32_0 + 0x6c);
  object_ptr = FUN_003d1d54(object2->s32_0, value3);
  walk_ptr = GT_LOAD_P(void, object2->voidptr_0);
  if ((walk_ptr + 0x98) == object_ptr)
  {
    object->u32_0 = 0;
    GT_STORE_P(object->ptr_4 , 0);
    goto label_1;
  }
  FUN_00330888(walk_ptr + 0x6c);
  item_ptr = FUN_c9b8_00328b18(walk_ptr + 8, 0x10, value5);
  FUN_b73d_00330b24(walk_ptr + 0x6c);
  if (item_ptr == 0)
  {
    object->u32_0 = 0;
    GT_STORE_P(object->ptr_4 , 0);
    FUN_003bbf7c(walk_ptr, object_ptr);
    goto label_1;
  }
  item_ptr->u32_0 = 0;
  item_ptr->u32_4 = 0;
  item_ptr->u32_8 = 0;
  item_ptr->u32_c = 0;
  record_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003d437c_ptr3, object2->ptr_4);
  walk_ptr = GT_LOAD_P(void, object2->voidptr_0);
  if (record_ptr != 0)
  {
    GT_STORE_P(record_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, record_ptr->ptr_4) + 1));
    node_ptr = (void *) (&record_ptr->ptr_4);
    node_ptr->s32_0 = node_ptr->s32_0 + 1;
    node_ptr->s32_0 = node_ptr->s32_0 + 1;
  }
  GT_STORE_P(frame.slot_2c[0] , FUN_0035e344(0x18));
  ((u32 *) GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]))[1] = 1;
  GT_STORE_P(GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0])->ptr_0 , (void *) gen_tbl_004c15e0);
  ((u32 *) GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]))[2] = 1;
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]))[3], (void *) ((void *) item_ptr));
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]))[4], (void *) walk_ptr);
  GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]))[5], (void *) ((void *) record_ptr));
  if (record_ptr != 0)
  {
    GT_STORE_P(record_ptr->ptr_4 , (void *) (GT_LOAD_P(u8, record_ptr->ptr_4) + 1));
    cursor = GT_LOAD_P(LocalView_p3_alclean_05_003d437c_ptr2, record_ptr->ptr_4);
    GT_STORE_P(record_ptr->ptr_4 , cursor + (-1));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003d437c_2, GT_LOAD_P(Vtable_003d437c_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
      cursor = GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, record_ptr->ptr_8);
      GT_STORE_P(record_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003d437c_2, GT_LOAD_P(Vtable_003d437c_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
      }
    }
  }
  if (GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]) == 0)
  {
    FUN_00105d98(item_ptr);
    FUN_003b93b4(walk_ptr, item_ptr);
    FUN_003baa18(walk_ptr + 0x98, record_ptr);
  }
  if ((record_ptr != 0) && ((scan_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003d437c_ptr2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , scan_ptr + (-1)), scan_ptr == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_003d437c_2, GT_LOAD_P(Vtable_003d437c_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr, item_ptr);
    scan_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, record_ptr->ptr_8);
    GT_STORE_P(record_ptr->ptr_8 , scan_ptr + (-1));
    if (scan_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003d437c_2, GT_LOAD_P(Vtable_003d437c_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr, item_ptr);
    }
  }
  FUN_0038a380(frame.slot_2c, item_ptr, item_ptr);
  if ((record_ptr != 0) && ((scan_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003d437c_ptr2, record_ptr->ptr_4), GT_STORE_P(record_ptr->ptr_4 , scan_ptr + (-1)), scan_ptr == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_003d437c_2, GT_LOAD_P(Vtable_003d437c_ptr3, record_ptr->ptr_0)->ptr_8)(record_ptr, 0);
    scan_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, record_ptr->ptr_8);
    GT_STORE_P(record_ptr->ptr_8 , scan_ptr + (-1));
    if (scan_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003d437c_2, GT_LOAD_P(Vtable_003d437c_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
    }
  }
  record_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]);
  GT_STORE_P(object_ptr->ptr_c , item_ptr);
  owner_ptr = ((void *) object_ptr) + 0x10;
  if (GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]) != 0)
  {
    ((u32 *) GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]))[2] = ((u32 *) GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]))[2] + 1;
  }
  node_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_05_003d437c_ptr3, owner_ptr->ptr_0);
  if (node_ptr == 0)
  {
    label_2:
    GT_STORE_P(owner_ptr->ptr_0 , record_ptr);

  }
  else
  {
    object_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, node_ptr->ptr_8);
    GT_STORE_P(node_ptr->ptr_8 , ((void *) object_ptr) + (-1));
    if (object_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003d437c_3, GT_LOAD_P(Vtable_003d437c_ptr2, node_ptr->ptr_0)->ptr_c)(node_ptr);
      goto label_2;
    }
    GT_STORE_P(owner_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]));
  }
  record_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]);
  GT_STORE_P(object->ptr_0 , (void *) ((void *) item_ptr));
  GT_STORE_P(object->ptr_4 , (void *) GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]));
  if (GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]) != 0)
  {
    ((u32 *) GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]))[1] = ((u32 *) GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]))[1] + 1;
    if ((GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]) != 0) && ((object_ptr = (LocalView_p3_alclean_05_003d437c_tmp *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]))[1], (void *) (((void *) object_ptr) + (-1))), object_ptr == ((void *) 1))))
    {
      GT_LOAD_FN(Vcall_003d437c_1, GT_LOAD_P(Vtable_003d437c_obj1, ((LocalView_p3_alclean_05_003d437c_obj1 *) GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, frame.slot_2c[0]));
      object_ptr = GT_LOAD_P(LocalView_p3_alclean_05_003d437c_tmp, record_ptr->ptr_8);
      GT_STORE_P(record_ptr->ptr_8 , ((void *) object_ptr) + (-1));
      if (object_ptr == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003d437c_2, GT_LOAD_P(Vtable_003d437c_ptr3, record_ptr->ptr_0)->ptr_c)(record_ptr, 0);
      }
    }
  }
  label_1:
  FUN_003b8fa0(object2);

  return object;
}
