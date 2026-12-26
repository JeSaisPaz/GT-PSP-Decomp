/* GT PSP EBOOT 0x00381348 - leaf helper */
#include "gen_bulk2_33_k.h"

void *gen_33_k_00381348(void *value, u32 value2)
{
  GenFrame_00381348 frame;
  frame.f_20[0] = value2;
  gen_callee_00272aac(value, frame.f_20);
  return value;
}
