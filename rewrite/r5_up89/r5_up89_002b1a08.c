/* GT PSP EBOOT 0x002b1a08 - leaf helper */
#include "r5_up89.h"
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

void r5_up89_002b1a08(void *value, u32 value2)
{
  GenFrame_002b1a08 frame;
  u32 result;
  result = gen_callee_5637a3_00257c20(0x20, 4);
  gen_callee_43d3c4_002b14cc(result, value2);
  frame.f_20[0] = result;
  gen_callee_da9045_0026c26c(value, frame.f_20);
  return;
}
