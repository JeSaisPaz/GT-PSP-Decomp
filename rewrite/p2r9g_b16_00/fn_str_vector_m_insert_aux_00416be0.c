/* GT PSP EBOOT 0x00416be0 - leaf helper */
#include "p2r9g_b16_00.h"
void fn_str_vector_m_insert_aux_00416be0(Arg0Object_43a4df *object, u32 *object2, void *value3)
{
  Frame_00416be0 frame;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  void *cursor;
  s32 offset;
  u32 *work_ptr;
  u32 *state_ptr;
  void *value_ptr;
  void *context_ptr;
  void *target;
  data_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  if (data_ptr != GT_LOAD_P(u8, object->ptr_8))
  {
    cursor = 0;
    if (data_ptr != 0)
    {
      thunk_FUN_00257a78(data_ptr, (void *) (((u8 *) data_ptr) + (-4)));
      cursor = (void *) GT_LOAD_P(void, object->voidptr_4);
    }
    GT_STORE_P(object->ptr_4 , (void *) (cursor + 4));
    thunk_FUN_b4f1_0023cc24(frame.slot_2c, value3);
    state_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_4)) + (-8));
    data_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) state_ptr) - ((u8 *) object2)) >> 2));
    if (data_ptr != 0)
    {
      cursor = 0;
      work_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_4)) + (-8));
      do
      {
        state_ptr = (u32 *) (((u8 *) state_ptr) + (-4));
        if (work_ptr != state_ptr)
        {
          FUN_00257ad8(work_ptr, *state_ptr);
        }
        cursor = cursor + 1;
        work_ptr = (u32 *) (((u8 *) work_ptr) + (-4));
      }
      while (data_ptr != cursor);
    }
    if (object2 != frame.slot_2c)
    {
      FUN_00257ad8(object2, frame.slot_2c[0]);
    }
    FUN_002579ec(frame.slot_2c);
    return;
  }
  context_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) ((__INTPTR_TYPE__) (((u8 *) data_ptr) - ((u8 *) GT_LOAD_P(void, object->voidptr_0))))))) >> 2));
  if (context_ptr == ((void *) ((__INTPTR_TYPE__) 0x3fffffff)))
  {
    context_ptr = (void *) FUN_91c7_00356ddc(gen_str_004a8bb0);
  }
  target = (void *) ((__INTPTR_TYPE__) 1);
  if (context_ptr != 0)
  {
    target = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) context_ptr)) << 1));
    data_ptr = (void *) ((__INTPTR_TYPE__) (-4));
    if (target < context_ptr)
      goto label_1;
  }
  data_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) target)) << 2));
  label_1:
  cursor = (void *) FUN_9d48_00257c20(data_ptr, 4);

  temp_ptr = (void *) FUN_00416b7c((void *) ((__INTPTR_TYPE__) object->s32_0), object2, cursor, frame.slot_2e);
  if (temp_ptr != 0)
  {
    thunk_FUN_00257a78(temp_ptr, value3);
  }
  value_ptr = (void *) FUN_00416b7c(object2, (void *) ((__INTPTR_TYPE__) object->s32_4), (void *) (((u8 *) temp_ptr) + 4), &frame.slot_2f);
  FUN_00416b38((void *) ((__INTPTR_TYPE__) object->s32_0), (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_30);
  offset = object->s32_0;
  if (offset != 0)
  {
    thunk_FUN_00331254(offset, (((u32) ((__UINTPTR_TYPE__) (GT_LOAD_P(u8, object->ptr_8) - offset))) >> 2) << 2, 4);
  }
  GT_STORE_P(object->ptr_8 , (void *) (((u32) ((__UINTPTR_TYPE__) data_ptr)) + cursor));
  GT_STORE_P(object->ptr_4 , (void *) value_ptr);
  GT_STORE_P(object->ptr_0 , (void *) cursor);
  return;
}
