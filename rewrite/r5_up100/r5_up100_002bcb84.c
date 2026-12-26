/* GT PSP EBOOT 0x002bcb84 - leaf helper */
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

void r5_up100_002bcb84(u32 value, u32 value2, u32 value3, u32 value4)
{
  u32 frame[4] = {0, 0, 0, 0};
  gen_callee_b74911_002bca14(value, value2, value3, frame, value4 & 0xff);
  return;
}
