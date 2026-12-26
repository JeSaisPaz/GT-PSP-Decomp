/* GT PSP EBOOT 0x001b089c - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b089c(Arg0Object_fc447a *value, u32 value2)
{
  Frame_001b089c frame;
  FUN_001dc288(value, value2);
  value->u32_234 = 0;
  frame.slot_1c = 0x3f000000;
  frame.slot_20 = 0;
  FUN_00164ed8(value, &frame.slot_20);
  return;
}
