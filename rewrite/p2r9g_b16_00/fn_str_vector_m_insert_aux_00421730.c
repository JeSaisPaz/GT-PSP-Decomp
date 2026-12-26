/* GT PSP EBOOT 0x00421730 - leaf helper */
#include "p2r9g_b16_00.h"
void fn_str_vector_m_insert_aux_00421730(Arg0Object_652170 *object, void *value2, void *value3)
{
  Frame_00421730 frame;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  s32 offset;
  void *data_ptr;
  s32 delta;
  void *work_ptr;
  void *state_ptr;
  void *value_ptr;
  void *context_ptr;
  call_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  if (call_ptr != GT_LOAD_P(u8, object->ptr_8))
  {
    offset = 0;
    if (call_ptr != 0)
    {
      FUN_e187_0026572c(call_ptr, (void *) (((u8 *) call_ptr) + (-4)));
      offset = object->s32_4;
    }
    object->s32_4 = offset + 4;
    FUN_0026572c(frame.slot_2c, value3);
    call_ptr = ((u8 *) GT_LOAD_P(void, object->voidptr_4)) + (-8);
    offset = (((u8 *) call_ptr) - ((u8 *) value2)) >> 2;
    if (0 < offset)
    {
      delta = 0;
      data_ptr = ((u8 *) GT_LOAD_P(void, object->voidptr_4)) + (-8);
      do
      {
        call_ptr = ((u8 *) call_ptr) + (-4);
        delta = delta + 1;
        FUN_0026623c(data_ptr, call_ptr);
        data_ptr = ((u8 *) data_ptr) + (-4);
      }
      while (offset != delta);
    }
    FUN_b3b3_0026623c(value2, frame.slot_2c);
    FUN_00265d68(frame.slot_2c);
    return;
  }
  state_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) call_ptr) - object->s32_0)))) >> 2));
  if (state_ptr == ((void *) ((__INTPTR_TYPE__) 0x3fffffff)))
  {
    state_ptr = (void *) FUN_91c7_00356ddc(gen_str_004acdec);
  }
  value_ptr = (void *) ((__INTPTR_TYPE__) 1);
  if (state_ptr != 0)
  {
    value_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) state_ptr)) << 1));
    call_ptr = (void *) ((__INTPTR_TYPE__) (-4));
    if (value_ptr < state_ptr)
      goto label_1;
  }
  call_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) value_ptr)) << 2));
  label_1:
  offset = FUN_00257c20(call_ptr, 4);

  context_ptr = (void *) FUN_732f_00421298(object->s32_0, value2, offset, frame.slot_2e);
  if (context_ptr != 0)
  {
    FUN_e187_0026572c(context_ptr, value3);
  }
  context_ptr = (void *) FUN_ea6b_00421298(value2, object->s32_4, (void *) (((u8 *) context_ptr) + 4), &frame.slot_2f);
  FUN_5f3d_00420f98(object->s32_0, object->s32_4, &frame.slot_30);
  delta = object->s32_0;
  if (delta != 0)
  {
    thunk_FUN_00331254(delta, (((u32) ((__UINTPTR_TYPE__) (GT_LOAD_P(u8, object->ptr_8) - delta))) >> 2) << 2, 4);
  }
  GT_STORE_P(object->ptr_8 , (void *) (((u8 *) call_ptr) + offset));
  GT_STORE_P(object->ptr_4 , (void *) context_ptr);
  object->s32_0 = offset;
  return;
}
