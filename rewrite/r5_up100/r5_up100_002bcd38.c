/* GT PSP EBOOT 0x002bcd38 - leaf helper */
#include "r5_up100.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up100_002bcd38(u32 value, u32 value2, GenObj_up100_arg2_cd63f9 *object3, u32 value4)
{
  GenFrame_002bcd38 frame;
  frame.f_24 = object3->f_4;
  frame.f_28 = object3->f_0;
  frame.f_30 = 0;
  frame.f_2c = 0;
  frame.f_20 = 0;
  frame.f_1c = 0;
  gen_callee_7f59ff_002bca14(value, value2, &frame.f_30, &frame.f_28, value4 & 0xff);
  return;
}
