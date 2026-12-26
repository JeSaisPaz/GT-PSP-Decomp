/* GT PSP EBOOT 0x002b5144 - leaf helper */
#include "r5_up92.h"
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

void r5_up92_002b5144(void *value, u32 value2, u32 value3)
{
  GenFrame_002b5144 frame;
  frame.f_20 = value2;
  frame.f_1c = value3;
  gen_callee_5aeeb5_002b5120(value, &frame.f_20);
  return;
}
