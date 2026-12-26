/* GT PSP EBOOT 0x00278a54 - leaf helper */
#include "r5_up48.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up48_00278a54(void *value, u32 value2, u32 value3)
{
  GenFrame_00278a54 frame;
  frame.f_30 = value3;
  gen_callee_d3d33c_0028e4f0(frame.f_2c, &frame.f_30);
  gen_callee_502b81_0028da38(frame.f_28, value2, frame.f_2c);
  gen_callee_a1b580_002785c8(value, frame.f_28);
  gen_callee_3403e7_002579ec(frame.f_28);
  gen_callee_3403e7_002579ec(frame.f_2c);
  return;
}
