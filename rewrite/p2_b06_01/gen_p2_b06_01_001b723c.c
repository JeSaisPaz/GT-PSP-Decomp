/* GT PSP EBOOT 0x001b723c - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001b723c(void)
{
  Frame_001b723c frame;
  FUN_001c5c34(frame.slot_20);
  FUN_002579ec(frame.slot_20);
  return frame.slot_20[0];
}
