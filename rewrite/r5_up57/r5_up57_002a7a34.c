/* GT PSP EBOOT 0x002a7a34 - leaf helper */
#include "r5_up57.h"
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

void *r5_up57_002a7a34(void *source, u32 input, u32 target, u32 payload)
{
  GenFrame_002a7a34 frame;
  u32 outcome;
  (void) input;
  callee_0033367c(frame.f_50, 0x40, gen_str_004af1b0, payload, target, payload);
  outcome = callee_00331f60(frame.f_50);
  callee_2c3978_003ead1c(source, frame.f_50, outcome);
  return source;
}
