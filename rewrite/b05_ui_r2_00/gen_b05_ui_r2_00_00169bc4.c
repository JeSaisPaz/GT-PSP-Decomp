/* GT PSP EBOOT 0x00169bc4 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_00169bc4(u32 *object, void *object2)
{
  Frame_00169bc4 frame;
  FUN_00165244(&frame.slot_20, object2);
  if (GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00169bc4_1, frame.slot_20) == 0)
  {
    FUN_00257b7c(gen_str_0049e880);
  }
  frame.slot_1c = GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00169bc4_1, frame.slot_20)->u32_90;
  thunk_FUN_6c6e_00272aac(frame.slot_18, &frame.slot_1c);
  if (object != frame.slot_18)
  {
    FUN_8cdc_00257ad8(object, frame.slot_18[0]);
  }
  FUN_002579ec(frame.slot_18);
  return FUN_002579ec(&frame.slot_20);
}
