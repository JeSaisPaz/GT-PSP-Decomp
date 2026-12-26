/* GT PSP EBOOT 0x0033e850 - leaf helper */
#include "p2r9s_b12_01.h"
void p2r9s_p2r9s_b12_01_0033e850(Arg0Object_efa5c6 *object, u32 value2, u32 value3, Arg3Object_a37de1 *value4, s32 value5, u32 value6, u32 value7, u32 value8)
{
  Frame_0033e850 frame;
  s32 state;
  LocalView_p2r9s_b12_01_0033e850_ptr *object_ptr;
  u32 status;
  u32 word;
  u32 value;
  s32 offset;
  u64 result;
  (void) value3;
  (void) value6;
  if ((value5 == 0x10) && ((state = FUN_0033b098(((void *) object) + 0x8dc, value2, value7, value8), state != 0)))
  {
    result = GT_LOAD_FN(Vcall_0033e850_1, GT_LOAD_P(Vtable_0033e850_object, object->ptr_0)->ptr_8c)(object, 0);
    FUN_00343ab8(frame.slot_550);
    frame.slot_53c = 0x2712;
    FUN_00343ad4(frame.slot_550, 0x20);
    object_ptr = (void *) thunk_FUN_00343b28(frame.slot_550, 0);
    object_ptr->u32_8 = 0;
    object_ptr->u32_c = 0;
    object_ptr->u32_10 = 0;
    object_ptr->u32_14 = 0;
    object_ptr->u32_18 = 0;
    object_ptr->u32_1c = 0;
    object_ptr->u32_0 = 0;
    object_ptr->u32_4 = 0;
    word = value4->u32_8;
    value = value4->u32_c;
    object_ptr->u64_10 = result;
    object_ptr->u32_8 = word;
    object_ptr->u32_c = value;
    offset = value4->s32_c;
    status = ((u32) result) - value4->s32_8;
    object_ptr->u32_18 = status;
    object_ptr->u32_1c = (((s32) (((u64) result) >> 0x20)) - offset) - ((u32) (((u32) result) < status));
    FUN_0033e618(object, state, frame.slot_550, 1);
    FUN_00343acc(frame.slot_550);
  }
  return;
}
