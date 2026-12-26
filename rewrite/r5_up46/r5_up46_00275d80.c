/* GT PSP EBOOT 0x00275d80 - leaf helper */
#include "r5_up46.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up46_00275d80(u32 source, u32 *source_object)
{
  GenFrame_00275d80 frame;
  frame.f_20 = source;
  callee_00272aac(frame.f_1c, &frame.f_20);
  if (source_object != frame.f_1c)
  {
    callee_421647_00257ad8(source_object, frame.f_1c[0]);
  }
  return callee_002579ec(frame.f_1c);
}
