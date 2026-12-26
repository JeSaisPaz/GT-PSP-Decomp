/* GT PSP EBOOT 0x002bd32c - leaf helper */
#include "r5_up101.h"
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

void r5_up101_002bd32c(u32 source, u32 input, u32 target)
{
  GenFrame_002bd32c frame;
  frame.f_18 = 0;
  frame.f_14 = 0;
  frame.f_20 = 0;
  frame.f_1c = 0;
  callee_002bd1e4(source, input, &frame.f_18, &frame.f_20, target & 0xff);
  return;
}
