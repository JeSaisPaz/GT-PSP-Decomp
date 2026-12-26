/* GT PSP EBOOT 0x002737cc - leaf helper */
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

void *fn_str_hbytestream_002737cc(void *source, u32 input)
{
  GenFrame_002737cc frame;
  callee_002901cc(&frame.f_7c);
  callee_002a5960(frame.f_74, &frame.f_7c);
  frame.f_80 = input;
  callee_39bb40_00272aac(frame.f_78, &frame.f_80);
  callee_002a6dc8(frame.f_74, frame.f_78);
  if (frame.f_7c == 0)
  {
    callee_00257b7c(gen_str_004ace7c);
  }
  callee_00272abc(source, frame.f_7c + 0x20);
  callee_3403e7_002579ec(frame.f_78);
  callee_002a56b4(frame.f_74);
  callee_5725f3_002579ec(&frame.f_7c);
  return source;
}
