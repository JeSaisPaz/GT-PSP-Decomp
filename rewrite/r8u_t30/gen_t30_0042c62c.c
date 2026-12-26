/* GT PSP EBOOT 0x0042c62c - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_0042c62c(void *value, u32 value2, void *value3)
{
  GenFrame_0042c62c frame;
  (void) value2;
  gen_callee_00265b3c(frame.f_28, gt_ptr_from_u32(value2));
  gen_callee_00268358(frame.f_30, value3);
  gen_callee_0042c5ec(frame.f_2c, frame.f_30);
  gen_callee2_002704f0(frame.f_24, frame.f_28, frame.f_2c);
  gen_callee_002785c8(value, frame.f_24);
  gen_callee3_002579ec(frame.f_24);
  gen_callee3_002579ec(frame.f_2c);
  gen_callee3_002579ec(frame.f_30);
  gen_callee_00265d68(frame.f_28);
  return;
}
