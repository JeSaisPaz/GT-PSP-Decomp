/* GT PSP EBOOT 0x0027882c - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_0027882c(void *value, u32 value2, u32 value3)
{
  GenFrame_0027882c frame;
  gen_callee_00270f00(frame.f_20, value2, value3);
  gen_callee_002785c8(value, frame.f_20);
  gen_callee2_002579ec(frame.f_20);
  return;
}
