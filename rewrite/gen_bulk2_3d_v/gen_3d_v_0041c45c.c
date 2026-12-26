/* GT PSP EBOOT 0x0041c45c - leaf helper */
#include "gen_bulk2_3d_v.h"

void gen_3d_v_0041c45c(void *value, u32 value2, void *value3)
{
  GenFrame_0041c45c frame;
  gen_callee_00272abc(frame.f_30, value3);
  gen_callee_003f3c60(frame.f_2c, frame.f_30);
  gen_callee_002704f0(frame.f_28, value2, frame.f_2c);
  gen_callee_002785c8(value, frame.f_28);
  gen_callee_002579ec(frame.f_28);
  gen_callee_002579ec(frame.f_2c);
  gen_callee_002579ec(frame.f_30);
  return;
}
