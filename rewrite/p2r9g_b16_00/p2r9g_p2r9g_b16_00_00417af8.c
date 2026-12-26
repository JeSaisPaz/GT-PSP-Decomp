/* GT PSP EBOOT 0x00417af8 - leaf helper */
#include "p2r9g_b16_00.h"
void *p2r9g_p2r9g_b16_00_00417af8(Arg0Object_71d401 *value, Arg1Object_9eba0d *object2)
{
  Frame_00417af8 frame;
  u32 *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  u32 offset;
  void *data_ptr;
  LocalView_p2r9g_b16_00_00417af8_tmp5 *object_ptr;
  void *work_ptr;
  void *state_ptr;
  state_ptr = ((void *) value) + 4;
  if (value->s32_8 != 0)
  {
    work_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_8);
    do
    {
      offset = *((u32 *) (GT_LOAD_P(u8, object_ptr->ptr_10) + (-0xc)));
      frame.slot_30 = offset;
      data_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) work_ptr) + (-0xc))));
      GT_STORE_P(((GT_PTR32(void) *) frame.slot_2c)[0], (void *) data_ptr);
      aux_ptr = (void *) frame.slot_2c;
      if (offset <= ((u32) ((__UINTPTR_TYPE__) data_ptr)))
      {
        aux_ptr = &frame.slot_30;
      }
      temp_ptr = (void *) FUN_00332170(GT_LOAD_P(u8, object_ptr->ptr_10), work_ptr, *aux_ptr);
      call_ptr = (void *) ((__INTPTR_TYPE__) (offset - ((s32) ((__INTPTR_TYPE__) data_ptr))));
      if (temp_ptr != 0)
      {
        call_ptr = temp_ptr;
      }
      if (((s32) ((__UINTPTR_TYPE__) call_ptr)) < 0)
      {
        call_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_c);
      }
      else
      {
        call_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
        state_ptr = object_ptr;
      }
      object_ptr = call_ptr;
    }
    while (call_ptr != 0);
  }
  return state_ptr;
}
