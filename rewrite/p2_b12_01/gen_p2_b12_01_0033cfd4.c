/* GT PSP EBOOT 0x0033cfd4 - leaf helper */
#include "p2_b12_01.h"
u32 gen_p2_b12_01_0033cfd4(Arg0Object_9e956a *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  (void) value2;
  (void) value3;
  (void) value4;
  Frame_0033cfd4 frame;
  s32 state;
  u32 result;
  u32 call_result;
  u8 word;
  LocalView_p2_b12_01_0033cfd4_ptr *object_ptr;
  FnPtr_0033cfd4_ptr2 data_word;
  word = 0;
  state = GT_LOAD_FN(Vcall_0033cfd4_1, GT_LOAD_P(Vtable_0033cfd4_obj1, ((LocalView_p2_b12_01_0033cfd4_obj1 *) GT_LOAD_P(LocalView_p2_b12_01_0033cfd4_ptr, value->ptr_b0))->ptr_0)->ptr_54)(GT_LOAD_P(LocalView_p2_b12_01_0033cfd4_ptr, value->ptr_b0), 0x4e9c, 0, 0, value5, value6);
  if ((-1) < state)
  {
    FUN_00343ab8(frame.slot_540);
    object_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033cfd4_ptr, value->ptr_b0);
    frame.slot_52c = 5;
    data_word = GT_LOAD_FN(FnPtr_0033cfd4_ptr2, GT_LOAD_P(Vtable_0033cfd4_ptr, object_ptr->ptr_0)->ptr_58);
    result = FUN_00343bc0(frame.slot_540, 0);
    call_result = FUN_00343bb4(frame.slot_540);
    state = (*data_word)(object_ptr, result, call_result, 0x4e9b);
    word = state != 0;
    FUN_00343acc(frame.slot_540);
  }
  return (u8) (word);
}
