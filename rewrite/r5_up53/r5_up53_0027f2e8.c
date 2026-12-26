/* GT PSP EBOOT 0x0027f2e8 - leaf helper */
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

void r5_up53_0027f2e8(void *value)
{
  GenFrame_0027f2e8 frame;
  u32 result;
  result = gen_callee_5637a3_00257c20(0x20, 4);
  gen_callee_c28b8a_0027eaf0(result, 0, (u32) ((u64)0), (u32) (((u64)0) >> 32));
  frame.f_20[0] = result;
  gen_callee_e7f6ce_00272ab4(value, frame.f_20);
  return;
}
