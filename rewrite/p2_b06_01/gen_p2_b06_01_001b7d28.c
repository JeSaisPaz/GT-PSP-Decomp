/* GT PSP EBOOT 0x001b7d28 - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001b7d28(u32 *object, void *object2)
{
  Frame_001b7d28 frame;
  FUN_1eba_001b73a8(&frame.slot_20, object2);
  if (GT_LOAD_P(LocalView_p2_b06_01_NestedView_001b7d28_1, frame.slot_20) == 0)
  {
    FUN_00257b7c(gen_str_004a1cb0);
  }
  frame.slot_1c = GT_LOAD_P(LocalView_p2_b06_01_NestedView_001b7d28_1, frame.slot_20)->u32_54;
  thunk_FUN_6c6e_00272aac(frame.slot_18, &frame.slot_1c);
  if (object != frame.slot_18)
  {
    FUN_8cdc_00257ad8(object, frame.slot_18[0]);
  }
  FUN_002579ec(frame.slot_18);
  return FUN_002579ec(&frame.slot_20);
}
