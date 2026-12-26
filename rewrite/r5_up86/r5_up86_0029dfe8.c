/* GT PSP EBOOT 0x0029dfe8 - leaf helper */
#include "r5_up86.h"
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

void *r5_up86_0029dfe8(void *value, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
  GenFrame_0029dfe8 frame;
  gen_callee_b5d1dd_0027f160(frame.f_20, ((u64) (u32) (value4) << 32) | (u32) (value3));
  gen_callee_fdebd6_00272abc(value, frame.f_20);
  gen_callee_3403e7_002579ec(frame.f_20);
  return value;
}
