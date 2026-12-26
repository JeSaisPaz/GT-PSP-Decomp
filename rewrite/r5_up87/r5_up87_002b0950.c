/* GT PSP EBOOT 0x002b0950 - leaf helper */
#include "r5_up87.h"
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

void r5_up87_002b0950(void *value)
{
  GenFrame_002b0950 frame;
  u32 result;
  s32 state;
  gen_callee_fedb89_00381eb8(&frame.f_1c, gen_arru8_0048c2bc, frame.f_1f);
  result = gen_callee_5637a3_00257c20(0x28, 4);
  gen_callee_0c438b_002b081c(result, &frame.f_1c);
  frame.f_18[0] = result;
  gen_callee_e7f6ce_00272ab4(value, frame.f_18);
  if (((GT_LOAD_P(u8, frame.f_1c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c) + (-0xc), &frame.f_20);
  }
  return;
}
