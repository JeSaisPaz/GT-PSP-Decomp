/* GT PSP EBOOT 0x003fcb08 - leaf helper */
#include "p2r9g_b15_01.h"
LocalView_p2r9g_b15_01_003fcb08_tmp7 *p2r9g_p2r9g_b15_01_003fcb08(Arg0Object_71d401 *value, Arg1Object_ca5ef5 *object2)
{
  Frame_003fcb08 frame;
  void *aux_ptr;
  void *temp_ptr;
  u32 *call_ptr;
  void *data_ptr;
  LocalView_p2r9g_b15_01_003fcb08_tmp4 *object_ptr;
  void *work_ptr;
  void *state_ptr;
  LocalView_p2r9g_b15_01_003fcb08_tmp7 *item_ptr;
  void *value_ptr;
  value_ptr = ((void *) value) + 4;
  item_ptr = value_ptr;
  if (value->s32_8 != 0)
  {
    state_ptr = (void *) GT_LOAD_P(u8, object2->ptr_0);
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_8);
    do
    {
      data_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, object_ptr->ptr_10) + (-0xc))));
      GT_STORE_P(((GT_PTR32(void) *) frame.slot_2c)[0], (void *) data_ptr);
      work_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) state_ptr) + (-0xc))));
      frame.slot_30 = (u32) ((__UINTPTR_TYPE__) work_ptr);
      call_ptr = (void *) frame.slot_2c;
      if (work_ptr < data_ptr)
      {
        call_ptr = &frame.slot_30;
      }
      aux_ptr = (void *) FUN_00332170(GT_LOAD_P(u8, object_ptr->ptr_10), state_ptr, *call_ptr);
      temp_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) data_ptr) - ((u8 *) work_ptr)));
      if (aux_ptr != 0)
      {
        temp_ptr = aux_ptr;
      }
      if (((s32) ((__UINTPTR_TYPE__) temp_ptr)) < 0)
      {
        temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_c);
      }
      else
      {
        temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
        item_ptr = (void *) object_ptr;
      }
      object_ptr = temp_ptr;
    }
    while (temp_ptr != 0);
  }
  if (item_ptr != value_ptr)
  {
    data_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, object2->ptr_0) + (-0xc))));
    frame.slot_30 = (u32) ((__UINTPTR_TYPE__) data_ptr);
    work_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, item_ptr->ptr_10) + (-0xc))));
    GT_STORE_P(((GT_PTR32(void) *) frame.slot_2c)[0], (void *) work_ptr);
    call_ptr = (void *) frame.slot_2c;
    if (data_ptr <= work_ptr)
    {
      call_ptr = &frame.slot_30;
    }
    state_ptr = (void *) FUN_00332170(GT_LOAD_P(u8, object2->ptr_0), GT_LOAD_P(u8, item_ptr->ptr_10), *call_ptr);
    object_ptr = (LocalView_p2r9g_b15_01_003fcb08_tmp4 *) ((__INTPTR_TYPE__) (((u8 *) data_ptr) - ((u8 *) work_ptr)));
    if (state_ptr != 0)
    {
      object_ptr = state_ptr;
    }
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) object_ptr)))
    {
      return item_ptr;
    }
  }
  return value_ptr;
}
