/* GT PSP EBOOT 0x0016965c - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_0016965c(u8 *value)
{
  Frame_0016965c frame;
  thunk_FUN_d970_00257ab8(frame.slot_20, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x24)) != frame.slot_20)
  {
    FUN_8cdc_00257ad8(value + 0x24, frame.slot_20[0]);
  }
  FUN_002579ec(frame.slot_20);
  return;
}
