/* GT PSP EBOOT 0x0020c3e0 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_0020c3e0(u32 *object, void *object2)
{
  Frame_0020c3e0 frame;
  FUN_0020bd80(&frame.slot_20, object2);
  if (GT_LOAD_P(LocalView_p2_b08_00_NestedView_0020c3e0_1, frame.slot_20) == 0)
  {
    FUN_00257b7c(gen_str_004a57a4);
  }
  frame.slot_1c = GT_LOAD_P(LocalView_p2_b08_00_NestedView_0020c3e0_1, frame.slot_20)->u32_50;
  thunk_FUN_6c6e_00272aac(frame.slot_18, &frame.slot_1c);
  if (object != frame.slot_18)
  {
    FUN_8cdc_00257ad8(object, frame.slot_18[0]);
  }
  FUN_002579ec(frame.slot_18);
  return FUN_002579ec(&frame.slot_20);
}
