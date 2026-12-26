/* GT PSP EBOOT 0x0042c55c - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_0042c55c(void *value, u32 value2, void *value3)
{
  GenFrame_0042c55c frame;
  gen_callee_002943e8(frame.f_30, value3);
  gen_callee_004289c0(frame.f_2c, frame.f_30);
  gen_callee_002704f0(frame.f_28, value2, frame.f_2c);
  gen_callee_002785c8(value, frame.f_28);
  gen_callee3_002579ec(frame.f_28);
  gen_callee3_002579ec(frame.f_2c);
  gen_callee3_002579ec(frame.f_30);
  return;
}
