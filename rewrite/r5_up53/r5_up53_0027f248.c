/* GT PSP EBOOT 0x0027f248 - leaf helper */
#include "r5_up53.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *r5_up53_0027f248(void *value, GenObj_up53_arg1_f809e4 *value2)
{
  GenFrame_0027f248 frame;
  gen_callee_1ab2d3_0027f160(frame.f_20, ((u64) (u32) (value2->f_1c) << 32) | (u32) (value2->f_18));
  gen_callee_fdebd6_00272abc(value, frame.f_20);
  gen_callee_3403e7_002579ec(frame.f_20);
  return value;
}
