/* GT PSP EBOOT 0x001b6264 - leaf helper */
#include "p2_b06_01.h"
u32 fn_str_mnodeevent_001b6264(u32 *object, void *object2)
{
  Frame_001b6264 frame;
  FUN_001b61e4(&frame.slot_20, object2);
  if (GT_LOAD_P(LocalView_p2_b06_01_001b6264_obj1, frame.slot_20) == 0)
  {
    FUN_00257b7c(gen_str_004a1c04);
  }
  frame.slot_1c = GT_LOAD_FN(Vcall_001b6264_1, GT_LOAD_P(Vtable_001b6264_obj1, GT_LOAD_P(LocalView_p2_b06_01_001b6264_obj1, frame.slot_20)->ptr_0)->ptr_114)(GT_LOAD_P(LocalView_p2_b06_01_001b6264_obj1, frame.slot_20));
  thunk_FUN_6c6e_00272aac(frame.slot_18, &frame.slot_1c);
  if (object != frame.slot_18)
  {
    FUN_8cdc_00257ad8(object, frame.slot_18[0]);
  }
  FUN_002579ec(frame.slot_18);
  return FUN_002579ec(&frame.slot_20);
}
