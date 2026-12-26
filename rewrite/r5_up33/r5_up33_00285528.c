/* GT PSP EBOOT 0x00285528 - leaf helper */
#include "r5_up33.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up33_00285528(u8 *object)
{
  GenFrame_00285528 frame;
  gen_callee_d00a04_002854c8(frame.f_20, 0);
  if (((void *) object) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
