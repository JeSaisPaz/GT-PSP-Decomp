/* GT PSP EBOOT 0x00278b20 - leaf helper */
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

void r5_up48_00278b20(void *value, u32 value2, u32 value3)
{
  GenFrame_00278b20 frame;
  gen_callee_5be321_0028da38(frame.f_20, value2, value3);
  gen_callee_a1b580_002785c8(value, frame.f_20);
  gen_callee_3403e7_002579ec(frame.f_20);
  return;
}
