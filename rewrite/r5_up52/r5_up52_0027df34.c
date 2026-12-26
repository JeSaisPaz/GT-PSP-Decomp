/* GT PSP EBOOT 0x0027df34 - leaf helper */
#include "r5_up52.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up52_0027df34(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_0027df34 frame;
  callee_0027d0f4(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    callee_00257b7c(gen_arru8_004ad5fc);
  }
  callee_0027deb4(frame.f_20[0]);
  return callee_5725f3_002579ec(frame.f_20);
}
