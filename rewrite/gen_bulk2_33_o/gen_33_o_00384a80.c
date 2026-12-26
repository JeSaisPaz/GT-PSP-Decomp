/* GT PSP EBOOT 0x00384a80 - leaf helper */
#include "gen_bulk2_33_o.h"

void *gen_33_o_00384a80(void *value, u32 value2)
{
  GenFrame_00384a80 frame;
  frame.f_20[0] = value2;
  gen_callee_00272aac(value, frame.f_20);
  return value;
}
