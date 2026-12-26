/* GT PSP EBOOT 0x0016057c - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_0016057c(u8 *object, s32 value2)
{
  Frame_0016057c frame;
  if (value2 == 0)
  {
    FUN_00293a6c(frame.slot_20, value2);
    if (((void *) object) != frame.slot_20)
    {
      FUN_8cdc_00257ad8(object, frame.slot_20[0]);
    }
    FUN_002579ec(frame.slot_20);
  }
  return;
}
