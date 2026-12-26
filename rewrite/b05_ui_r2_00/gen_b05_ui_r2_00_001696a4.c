/* GT PSP EBOOT 0x001696a4 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001696a4(Arg0Object_daa704 *value, u32 value2)
{
  Frame_001696a4 frame;
  thunk_FUN_d970_00257ab8(frame.slot_20, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0xa0) != frame.slot_20)
  {
    FUN_8cdc_00257ad8(((void *) value) + 0xa0, frame.slot_20[0]);
  }
  FUN_002579ec(frame.slot_20);
  if (value->s32_d0 != 0)
  {
    FUN_0016965c(value->s32_d0, value2, value);
  }
  FUN_001b668c(value, value2);
  return;
}
