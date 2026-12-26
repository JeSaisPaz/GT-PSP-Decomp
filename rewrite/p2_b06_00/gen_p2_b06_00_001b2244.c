/* GT PSP EBOOT 0x001b2244 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b2244(u32 value, u32 value2)
{
  Frame_001b2244 frame;
  FUN_00232c3c(frame.slot_20);
  if (frame.slot_20[0] == 0)
  {
    FUN_00257b7c(gen_str_004a1910);
  }
  FUN_00230da8(frame.slot_20[0], gen_str_004a1918);
  FUN_4202_002579ec(frame.slot_20);
  FUN_001b201c(value, value2);
  return;
}
