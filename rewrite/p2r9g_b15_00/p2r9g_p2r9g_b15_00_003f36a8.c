/* GT PSP EBOOT 0x003f36a8 - leaf helper */
#include "p2r9g_b15_00.h"
LocalView_p2r9g_b15_00_003f36a8_tmp2 *p2r9g_p2r9g_b15_00_003f36a8(Arg0Object_bbd30e *value, Arg1Object_29b311 *value2, Arg2Object_0642b5 *object3)
{
  Frame_003f36a8 frame;
  void *aux_ptr;
  LocalView_p2r9g_b15_00_003f36a8_tmp2 *object_ptr;
  LocalView_p2r9g_b15_00_003f36a8_tmp3 *item_ptr;
  u32 *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  void *work_ptr;
  if ((((void *) value) + 4) == value2)
  {
    if (value->s32_14 != 0)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003f36a8_tmp2, value->ptr_10);
      call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, object_ptr->ptr_10) + (-0xc))));
      frame.slot_60 = (u32) ((__UINTPTR_TYPE__) call_ptr);
      data_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003f36a8_tmp2, object3->ptr_0)) + (-0xc))));
      GT_STORE_P(((GT_PTR32(void) *) frame.slot_5c)[0], (void *) data_ptr);
      temp_ptr = (void *) frame.slot_5c;
      if (call_ptr <= data_ptr)
      {
        temp_ptr = &frame.slot_60;
      }
      aux_ptr = gt_ptr_from_u32((u32) FUN_2412_00332170(GT_LOAD_P(u8, object_ptr->ptr_10), GT_LOAD_P(LocalView_p2r9g_b15_00_003f36a8_tmp2, object3->ptr_0), *temp_ptr));
      item_ptr = (LocalView_p2r9g_b15_00_003f36a8_tmp3 *) ((__INTPTR_TYPE__) (((u8 *) call_ptr) - ((u8 *) data_ptr)));
      if (aux_ptr != 0)
      {
        item_ptr = aux_ptr;
      }
      if (((s32) ((__UINTPTR_TYPE__) item_ptr)) < 0)
      {
        label_1:
        object_ptr = (void *) FUN_003f3448(value, 0, object_ptr, object3);

        return object_ptr;
      }
    }
    object_ptr = (void *) gt_ptr_from_u32((u32) FUN_003f354c(value, object3));
    return object_ptr;
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003f36a8_tmp2, object3->ptr_0);
  call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((void *) object_ptr) + (-12))));
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_5c)[0], (void *) call_ptr);
  data_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003f36a8_tmp3, value2->ptr_10)) + (-0xc))));
  frame.slot_60 = (u32) ((__UINTPTR_TYPE__) data_ptr);
  temp_ptr = &frame.slot_60;
  if (call_ptr <= data_ptr)
  {
    temp_ptr = (void *) frame.slot_5c;
  }
  work_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003f36a8_tmp3, value2->ptr_10);
  aux_ptr = gt_ptr_from_u32((u32) FUN_21be_00332170(object_ptr, work_ptr, *temp_ptr));
  item_ptr = (LocalView_p2r9g_b15_00_003f36a8_tmp3 *) ((__INTPTR_TYPE__) (((u8 *) call_ptr) - ((u8 *) data_ptr)));
  if (aux_ptr != 0)
  {
    item_ptr = aux_ptr;
  }
  if (((s32) ((__UINTPTR_TYPE__) item_ptr)) < 0)
  {
    item_ptr = (void *) value2;
    if (value2 != GT_LOAD_P(void, value->voidptr_c))
    {
      object_ptr = (void *) FUN_0035b174(value2);
      call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, object_ptr->ptr_10) + (-0xc))));
      frame.slot_60 = (u32) ((__UINTPTR_TYPE__) call_ptr);
      data_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003f36a8_tmp2, object3->ptr_0)) + (-0xc))));
      GT_STORE_P(((GT_PTR32(void) *) frame.slot_5c)[0], (void *) data_ptr);
      temp_ptr = &frame.slot_60;
      if (data_ptr < call_ptr)
      {
        temp_ptr = (void *) frame.slot_5c;
      }
      work_ptr = gt_ptr_from_u32((u32) FUN_2412_00332170(GT_LOAD_P(u8, object_ptr->ptr_10), GT_LOAD_P(LocalView_p2r9g_b15_00_003f36a8_tmp2, object3->ptr_0), *temp_ptr));
      aux_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) call_ptr) - ((u8 *) data_ptr)));
      if (work_ptr != 0)
      {
        aux_ptr = work_ptr;
      }
      if ((-1) < ((s32) ((__UINTPTR_TYPE__) aux_ptr)))
      {
        object_ptr = (void *) gt_ptr_from_u32((u32) FUN_003f354c(value, object3));
        return object_ptr;
      }
      if (object_ptr->s32_c == 0)
        goto label_1;
    }
    label_2:
    object_ptr = (void *) FUN_9ca3_003f3448(value, item_ptr, item_ptr, object3);

  }
  else
  {
    call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) work_ptr) + (-0xc))));
    GT_STORE_P(((GT_PTR32(void) *) frame.slot_5c)[0], (void *) call_ptr);
    data_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((void *) object_ptr) + (-12))));
    frame.slot_60 = (u32) ((__UINTPTR_TYPE__) data_ptr);
    temp_ptr = &frame.slot_60;
    if (call_ptr <= data_ptr)
    {
      temp_ptr = (void *) frame.slot_5c;
    }
    item_ptr = gt_ptr_from_u32((u32) FUN_8f78_00332170(GT_LOAD_P(LocalView_p2r9g_b15_00_003f36a8_tmp3, value2->ptr_10), object_ptr, *temp_ptr));
    object_ptr = (LocalView_p2r9g_b15_00_003f36a8_tmp2 *) ((__INTPTR_TYPE__) (((u8 *) call_ptr) - ((u8 *) data_ptr)));
    if (item_ptr != 0)
    {
      object_ptr = (void *) item_ptr;
    }
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) object_ptr)))
    {
      return (void *) value2;
    }
    if (((void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003f36a8_tmp2, value->ptr_10)) != value2)
    {
      item_ptr = (void *) FUN_0035b100(value2);
      call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b15_00_003f36a8_tmp2, object3->ptr_0)) + (-0xc))));
      frame.slot_60 = (u32) ((__UINTPTR_TYPE__) call_ptr);
      data_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, item_ptr->ptr_10) + (-0xc))));
      GT_STORE_P(((GT_PTR32(void) *) frame.slot_5c)[0], (void *) data_ptr);
      temp_ptr = &frame.slot_60;
      if (data_ptr < call_ptr)
      {
        temp_ptr = (void *) frame.slot_5c;
      }
      aux_ptr = gt_ptr_from_u32((u32) FUN_21be_00332170(GT_LOAD_P(LocalView_p2r9g_b15_00_003f36a8_tmp2, object3->ptr_0), GT_LOAD_P(u8, item_ptr->ptr_10), *temp_ptr));
      object_ptr = (LocalView_p2r9g_b15_00_003f36a8_tmp2 *) ((__INTPTR_TYPE__) (((u8 *) call_ptr) - ((u8 *) data_ptr)));
      if (aux_ptr != 0)
      {
        object_ptr = aux_ptr;
      }
      if ((-1) < ((s32) ((__UINTPTR_TYPE__) object_ptr)))
      {
        object_ptr = (void *) gt_ptr_from_u32((u32) FUN_003f354c(value, object3));
        return object_ptr;
      }
      if (value2->s32_c != 0)
        goto label_2;
    }
    object_ptr = (void *) FUN_003f3448(value, 0, value2, object3);
  }
  return object_ptr;
}
