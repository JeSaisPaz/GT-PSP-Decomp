/* GT PSP EBOOT 0x00215020 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_00215020(u8 *value, u32 value2, u32 value3)
{
  Frame_00215020 frame;
  (void) value2;
  FUN_001b73a8(frame.slot_20, value3);
  if (((void *) (value + 0x14)) != frame.slot_20)
  {
    FUN_8cdc_00257ad8(value + 0x14, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
