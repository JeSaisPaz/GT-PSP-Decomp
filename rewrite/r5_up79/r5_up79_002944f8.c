/* GT PSP EBOOT 0x002944f8 - leaf helper */
#include "r5_up79.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up79_002944f8(u32 source, u32 input, void *target)
{
  GenFrame_002944f8 frame;
  frame.f_20 = input;
  callee_00272aac(frame.f_1c, &frame.f_20);
  callee_002a3464(source, target, frame.f_1c);
  callee_3403e7_002579ec(frame.f_1c);
  return source;
}
