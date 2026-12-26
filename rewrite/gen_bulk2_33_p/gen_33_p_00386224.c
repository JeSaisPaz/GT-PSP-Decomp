/* GT PSP EBOOT 0x00386224 - leaf helper */
#include "gen_bulk2_33_p.h"

void *gen_33_p_00386224(void *value, u32 value2)
{
  GenFrame_00386224 frame;
  frame.f_20[0] = value2;
  gen_callee_00272aac(value, frame.f_20);
  return value;
}
