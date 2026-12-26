/* GT PSP EBOOT 0x0028de1c - leaf helper */
#include "r5_up39.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up39_0028de1c(u8 *value, u32 value2, u32 value3)
{
  GenFrame_0028de1c frame;
  (void) value2;
  gen_callee_37ec42_0028e548(frame.f_20, value3);
  if (((void *) (value + 0x14)) != frame.f_20)
  {
    gen_callee_421647_00257ad8(value + 0x14, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
