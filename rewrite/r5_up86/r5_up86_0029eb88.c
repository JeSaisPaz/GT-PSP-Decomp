/* GT PSP EBOOT 0x0029eb88 - leaf helper */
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

void *r5_up86_0029eb88(void *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  GenFrame_0029eb88 frame;
  gen_callee_4f31ec_002ad9b0(frame.f_20, value2);
  gen_callee_fdebd6_00272abc(value, frame.f_20);
  gen_callee_3403e7_002579ec(frame.f_20);
  return value;
}
