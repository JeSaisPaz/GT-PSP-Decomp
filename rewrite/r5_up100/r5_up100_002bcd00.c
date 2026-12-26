/* GT PSP EBOOT 0x002bcd00 - leaf helper */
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

void r5_up100_002bcd00(u32 value, u32 value2, GenObj_up100_arg2_cd63f9 *object3, u32 value4)
{
  GenFrame_002bcd00 frame;
  frame.f_1c = object3->f_4;
  frame.f_20 = object3->f_0;
  frame.f_18 = 0;
  frame.f_14 = 0;
  gen_callee_ff5ca3_002bcaac(value, value2, &frame.f_20, value4 & 0xff);
  return;
}
