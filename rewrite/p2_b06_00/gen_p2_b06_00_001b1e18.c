/* GT PSP EBOOT 0x001b1e18 - leaf helper */
#include "p2_b06_00.h"
void *gen_p2_b06_00_001b1e18(void *value, u32 value2)
{
  Frame_001b1e18 frame;
  frame.slot_20[0] = FUN_001b1e10(value2);
  if (frame.slot_20[0] == 0)
  {
    thunk_FUN_15a5_00257ab8(value, gen_arrs32_004f2ed8);
  }
  else
  {
    thunk_FUN_15a5_00257ab8(value, frame.slot_20);
  }
  return value;
}
