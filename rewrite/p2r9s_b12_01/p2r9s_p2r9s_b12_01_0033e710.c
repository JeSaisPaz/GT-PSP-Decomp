/* GT PSP EBOOT 0x0033e710 - leaf helper */
#include "p2r9s_b12_01.h"
void p2r9s_p2r9s_b12_01_0033e710(Arg0Object_80ff9e *object, s8 value2)
{
  Frame_0033e710 frame;
  u32 state;
  LocalView_p2r9s_b12_01_0033e710_ptr *object_ptr;
  u32 result;
  u32 word;
  u32 offset;
  u32 status;
  u64 call_result;
  u32 delta;
  u32 distance;
  u32 stride;
  call_result = GT_LOAD_FN(Vcall_0033e710_1, GT_LOAD_P(Vtable_0033e710_obj1, ((LocalView_p2r9s_b12_01_0033e710_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_1c)(((LocalView_p2r9s_b12_01_0033e710_obj1 *) GT_LOAD_P(void, object->voidptr_b0)), gt_ptr_from_u32(value2));
  state = ((u32) call_result) - object->s32_918;
  word = (((s32) (((u64) call_result) >> 0x20)) - object->s32_91c) - ((u32) (((u32) call_result) < state));
  offset = ((s32) word) >> 0x1f;
  delta = offset ^ state;
  status = delta - offset;
  distance = (u32) (delta < status);
  stride = (offset ^ word) - offset;
  if ((((value2 != '\0') || (0 < ((s32) (stride - distance)))) || ((stride == distance) && (20000 < status))) || ((GT_LOAD_P(LocalView_p2r9s_b12_01_NestedView_0033e710_1, object->ptr_930)->s32_644 != 100) && ((0 < ((s32) (stride - distance))) || ((stride == distance) && (3000 < status)))))
  {
    FUN_00343ab8(frame.slot_550);
    frame.slot_53c = 2;
    FUN_00343ad4(frame.slot_550, 0x10);
    object_ptr = (void *) thunk_FUN_00343b28(frame.slot_550, 0);
    object_ptr->u64_8 = call_result;
    object_ptr->u32_0 = 0;
    object_ptr->u32_4 = 0;
    object->u64_918 = call_result;
    result = GT_LOAD_FN(Vcall_0033e710_2, GT_LOAD_P(Vtable_0033e710_object, object->ptr_0)->ptr_94)(object);
    FUN_0033e6a8(object, result, frame.slot_550, 1);
    FUN_00343acc(frame.slot_550);
  }
  return;
}
