/* GT PSP EBOOT 0x0016185c - leaf helper */
#include "g3_missing.h"
u32 fn_str_mwidgetevent_0016185c(u32 *object, void *object2)
{
  Frame_0016185c frame;
  FUN_001617bc(&frame.slot_20, object2);
  if (GT_LOAD_P(LocalView_g3_missing_0016185c_obj1, frame.slot_20) == 0)
  {
    FUN_00257b7c(gen_str_0049e498);
  }
  frame.slot_1c = GT_LOAD_FN(Vcall_0016185c_1, GT_LOAD_P(Vtable_0016185c_obj1, GT_LOAD_P(LocalView_g3_missing_0016185c_obj1, frame.slot_20)->ptr_0)->ptr_118)(GT_LOAD_P(LocalView_g3_missing_0016185c_obj1, frame.slot_20));
  thunk_FUN_00257ab8(frame.slot_18, &frame.slot_1c);
  if (object != frame.slot_18)
  {
    FUN_8cdc_00257ad8(object, frame.slot_18[0]);
  }
  FUN_002579ec(frame.slot_18);
  return FUN_002579ec(&frame.slot_20);
}
