/* GT PSP EBOOT 0x001b659c - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b659c(Arg0Object_533db7 *value)
{
  s32 state;
  state = FUN_00272e88(value);
  if (state == 0)
  {
    value->u32_60 = (value->u32_60 & 0xfffffffc) | 1;
  }
  return;
}
