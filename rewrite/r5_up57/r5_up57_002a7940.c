/* GT PSP EBOOT 0x002a7940 - leaf helper */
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

void *r5_up57_002a7940(void *source, u64 value)
{
  GenFrame_002a7940 frame;
  u32 outcome;
  callee_70b958_00333640(frame.f_30, gen_arru8_004af198, (u32) value, (u32) (value >> 0x20));
  outcome = callee_00331f60(frame.f_30);
  callee_2c3978_003ead1c(source, frame.f_30, outcome);
  return source;
}
