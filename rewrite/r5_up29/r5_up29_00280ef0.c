/* GT PSP EBOOT 0x00280ef0 - leaf helper */
#include "r5_up29.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *r5_up29_00280ef0(void *value, u32 value2)
{
  GenFrame_00280ef0 frame;
  frame.f_20[0] = value2;
  gen_callee_7b9486_00280ee8(value, frame.f_20);
  return value;
}
