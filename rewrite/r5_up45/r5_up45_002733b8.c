/* GT PSP EBOOT 0x002733b8 - leaf helper */
#include "r5_up45.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up45_002733b8(u32 source, u32 value2)
{
  GenFrame_002733b8 frame;
  callee_0029011c(frame.f_7c, value2);
  callee_002a5960(frame.f_74, frame.f_7c);
  frame.f_80 = source;
  callee_39bb40_00272aac(frame.f_78, &frame.f_80);
  callee_002a70b4(frame.f_74, frame.f_78);
  callee_3403e7_002579ec(frame.f_78);
  callee_002a56b4(frame.f_74);
  return callee_3403e7_002579ec(frame.f_7c);
}
