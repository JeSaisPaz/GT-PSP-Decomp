/* GT PSP EBOOT 0x0010b664 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010b664(Arg0Object_1ab02a *value, void *value2, Arg2Object_616ff7 *object3)
{
  Frame_0010b664 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  LocalView_b04_course_r2_00_0010b664_ptr *object_ptr;
  s32 state;
  s32 status;
  LocalView_b04_course_r2_00_0010b664_ptr2 *item_ptr;
  s32 offset;
  s32 mode;
  frame.slot_5c = GT_LOAD_FN(Vcall_0010b664_1, GT_LOAD_P(Vtable_0010b664_object3, object3->ptr_0)->ptr_8)(object3, value2, object3);
  frame.slot_60 = FUN_002b4718(value2);
  object_ptr = (void *) (&frame.slot_5c);
  if (frame.slot_60 < frame.slot_5c)
  {
    object_ptr = (void *) (&frame.slot_60);
  }
  mode = object_ptr->s32_0;
  if (0 < mode)
  {
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_0010b664_object3, object3->ptr_0);
    offset = 0;
    while (1)
    {
      item_ptr = 0;
      object_ptr = (void *) GT_LOAD_FN(Vcall_0010b664_2, GT_LOAD_P(Vtable_0010b664_object3, object3->ptr_0)->ptr_c)(object3, offset, 0);
      if ((object_ptr != 0) && ((state = GT_LOAD_FN(Vcall_0010b664_3, GT_LOAD_P(Vtable_0010b664_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr), 0 < state)))
      {
        item_ptr = (void *) GT_LOAD_FN(Vcall_0010b664_4, GT_LOAD_P(Vtable_0010b664_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0);
      }
      state = GT_LOAD_FN(Vcall_0010b664_3, GT_LOAD_P(Vtable_0010b664_ptr2, item_ptr->ptr_0)->ptr_24)(item_ptr);
      status = value->s32_80;
      value->s32_80 = state;
      GT_LOAD_FN(Vcall_0010b664_5, GT_LOAD_P(Vtable_0010b664_ptr2, item_ptr->ptr_0)->ptr_10)(item_ptr, frame.slot_58);
      FUN_002b4a28(value2, offset, frame.slot_58);
      GT_LOAD_FN(Vcall_0010b664_5, GT_LOAD_P(Vtable_0010b664_ptr2, item_ptr->ptr_0)->ptr_14)(item_ptr, frame.slot_4c);
      FUN_002b4930(value2, offset, frame.slot_4c);
      if (state == status)
      {
        GT_LOAD_FN(Vcall_0010b664_5, GT_LOAD_P(Vtable_0010b664_ptr2, item_ptr->ptr_0)->ptr_18)(item_ptr, frame.slot_58);
        FUN_002b4a04(value2, offset, frame.slot_58);
      }
      else
      {
        FUN_002b4720(value2, offset);
      }
      value = ((void *) value) + 4;
      FUN_002b497c(1.0f, value2, offset, 0);
      if (mode == (offset + 1))
        break;
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_0010b664_object3, object3->ptr_0);
      offset = offset + 1;
    }

  }
  return;
}
