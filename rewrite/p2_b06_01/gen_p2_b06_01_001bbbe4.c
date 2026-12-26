/* GT PSP EBOOT 0x001bbbe4 - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001bbbe4(u8 *value, u32 value2)
{
  Frame_001bbbe4 frame;
  FUN_001ddabc(value, value2);
  FUN_003304e0(value + 0x2b0);
  thunk_FUN_d970_00257ab8(frame.slot_20, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x264)) != frame.slot_20)
  {
    FUN_8cdc_00257ad8(value + 0x264, frame.slot_20[0]);
  }
  FUN_002579ec(frame.slot_20);
  return FUN_0033057c(value + 0x2b0);
}
