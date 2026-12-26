/* GT PSP EBOOT 0x00269334 - leaf helper */
#include "r5_up25.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void *r5_up25_00269334(void *source, s32 input)
{
  GenFrame_00269334 frame;
  callee_666825_002692d4(frame.f_20, input + 0x14);
  callee_fdebd6_00272abc(source, frame.f_20);
  callee_3403e7_002579ec(frame.f_20);
  return source;
}
