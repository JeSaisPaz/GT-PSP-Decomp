/* GT PSP EBOOT 0x00287d1c - leaf helper */
#include "r5_up36.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up36_00287d1c(u8 *source_object, u32 source)
{
  GenFrame_00287d1c frame;
  callee_ba012e_00287098(frame.f_20, source, 0, 0);
  if (((void *) source_object) != frame.f_20)
  {
    callee_421647_00257ad8(source_object, frame.f_20[0]);
  }
  return callee_3403e7_002579ec(frame.f_20);
}
