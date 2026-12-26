/* GT PSP EBOOT 0x00214fd0 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_00214fd0(u8 *value)
{
  Frame_00214fd0 frame;
  FUN_002596d0(value);
  thunk_FUN_422e_001b6c3c(frame.slot_20, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x14)) != frame.slot_20)
  {
    FUN_8cdc_00257ad8(value + 0x14, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
