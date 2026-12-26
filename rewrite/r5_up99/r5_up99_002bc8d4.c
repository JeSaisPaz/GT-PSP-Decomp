/* GT PSP EBOOT 0x002bc8d4 - leaf helper */
#include "r5_up99.h"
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

void r5_up99_002bc8d4(u32 value, u32 value2)
{
  GenFrame_002bc8d4 frame;
  frame.f_20 = 0;
  frame.f_1c = 0;
  gen_callee_630768_002bc880(value, &frame.f_20, value2);
  return;
}
