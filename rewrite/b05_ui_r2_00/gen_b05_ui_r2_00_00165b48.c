/* GT PSP EBOOT 0x00165b48 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_00165b48(u8 *value)
{
  Frame_00165b48 frame;
  FUN_001b6630(value);
  thunk_FUN_d970_00257ab8(frame.slot_20, gen_arrs32_004f2ed8);
  if (((void *) (value + 0xa0)) != frame.slot_20)
  {
    FUN_8cdc_00257ad8(value + 0xa0, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
