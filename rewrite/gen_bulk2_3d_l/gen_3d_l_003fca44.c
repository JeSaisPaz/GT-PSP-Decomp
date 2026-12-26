/* GT PSP EBOOT 0x003fca44 - leaf helper */
#include "gen_bulk2_3d_l.h"

void gen_3d_l_003fca44(void *value, u32 value2, void *value3)
{
  GenFrame_003fca44 frame;
  gen_callee_001b6c2c(frame.f_30, value3);
  gen_callee_003fca04(frame.f_2c, frame.f_30);
  gen_callee_002704f0(frame.f_28, value2, frame.f_2c);
  gen_callee_002785c8(value, frame.f_28);
  gen_callee_002579ec(frame.f_28);
  gen_callee_002579ec(frame.f_2c);
  gen_callee_002579ec(frame.f_30);
  return;
}
