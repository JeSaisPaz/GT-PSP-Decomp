/* GT PSP EBOOT 0x001b6c4c - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001b6c4c(void)
{
  Frame_001b6c4c frame;
  FUN_001c5c34(frame.slot_20);
  FUN_002579ec(frame.slot_20);
  return frame.slot_20[0];
}
