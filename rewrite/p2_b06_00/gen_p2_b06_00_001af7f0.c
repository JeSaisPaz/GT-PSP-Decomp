/* GT PSP EBOOT 0x001af7f0 - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_001af7f0(u8 *value)
{
  Frame_001af7f0 frame;
  FUN_001fc4d0(value);
  thunk_FUN_d970_00257ab8(frame.slot_20, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x11c)) != frame.slot_20)
  {
    FUN_8cdc_00257ad8(value + 0x11c, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
