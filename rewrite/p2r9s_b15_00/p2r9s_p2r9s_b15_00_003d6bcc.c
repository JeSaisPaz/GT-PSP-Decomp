/* GT PSP EBOOT 0x003d6bcc - leaf helper */
#include "p2r9s_b15_00.h"
void p2r9s_p2r9s_b15_00_003d6bcc(Arg0Object_504053 *object, void *value2, s32 value3)
{
  Frame_003d6bcc frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s32 state;
  void *aux_ptr;
  void *temp_ptr = 0; /* original s0 is unwritten if value3 == 0 skips the loop; 0 matches the allowed deterministic choice. */
  void *call_ptr;
  void *data_ptr;
  void *work_ptr;
  LocalView_p2r9s_b15_00_003d6bcc_ptr *object_ptr;
  s32 offset;
  void *state_ptr;
  u8 *object_bytes = (u8 *) object;
  state_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) value2) - object_bytes));
  if (((s32) (__INTPTR_TYPE__) state_ptr) < 0x88)
  {
    return;
  }
  if (value3 != 0)
  {
    frame.slot_3c = 0;
    offset = value3;
    do
    {
      data_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) object)[(((((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 3) - (((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 0x1f)) >> 1) * 2]);
      work_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
      GT_STORE_P(frame.slot_40 , (void *) (((u8 *) value2) + (-8)));
      state = FUN_aae9_00331fd8(work_ptr, data_ptr);
      offset = offset + (-1);
      if (state < 0)
      {
        call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) value2) + (-8))));
        state = FUN_aae9_00331fd8(data_ptr, call_ptr);
        if (state < 0)
        {
          label_1:
          object_ptr = ((void *) object) + (((((((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 3) - (((u32) ((__UINTPTR_TYPE__) state_ptr)) >> 0x1f)) >> 1) * 2) * 4);

          goto label_2;
        }
        state_ptr = (void *) FUN_a994_00331fd8(work_ptr, call_ptr);
        if (((s32) ((__UINTPTR_TYPE__) state_ptr)) < 0)
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003d6bcc_ptr, frame.slot_40);
          goto label_2;
        }
        frame.slot_50 = object->u32_0;
        object_ptr = (void *) object;
      }
      else
      {
        call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) value2) + (-8))));
        state = FUN_aae9_00331fd8(work_ptr, call_ptr);
        object_ptr = (void *) object;
        if ((-1) < state)
        {
          state = FUN_aae9_00331fd8(data_ptr, call_ptr);
          if ((-1) < state)
            goto label_1;
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b15_00_003d6bcc_ptr, frame.slot_40);
        }
        label_2:
        frame.slot_50 = object_ptr->u32_0;

      }
      frame.slot_4c = object_ptr->u32_4;
      frame.slot_3c = frame.slot_3c + 1;
      temp_ptr = (void *) FUN_003d66d8(object, value2, &frame.slot_50, call_ptr);
      p2r9s_p2r9s_b15_00_003d6bcc(temp_ptr, value2, offset);
      state_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) temp_ptr) - object_bytes));
      if (((s32) (__INTPTR_TYPE__) state_ptr) < 0x88)
      {
        return;
      }
      value2 = temp_ptr;
    }
    while (frame.slot_3c != value3);
  }
  FUN_003d6a80(object, value2, value2, temp_ptr);
  return;
}
