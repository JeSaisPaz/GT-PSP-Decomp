/* GT PSP EBOOT 0x001664e0 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001664e0(u32 value)
{
  Frame_001664e0 frame;
  s32 state;
  state = FUN_e041_00162174(value);
  if (state != 0)
  {
    FUN_0016635c(value, 0, 0, frame.slot_20, frame.slot_1c);
    FUN_00162e24(value, frame.slot_20, frame.slot_1c);
  }
  return;
}
