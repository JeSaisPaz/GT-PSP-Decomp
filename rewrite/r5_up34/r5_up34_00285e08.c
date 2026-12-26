/* GT PSP EBOOT 0x00285e08 - leaf helper */
#include "r5_up34.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up34_00285e08(u32 *object)
{
  GenFrame_00285e08 frame;
  s32 state;
  gen_callee_fedb89_00381eb8(&frame.f_1c, gen_arru8_0048b614, frame.f_1f);
  gen_callee_2b1158_00285da8(frame.f_18, &frame.f_1c);
  if (object != frame.f_18)
  {
    gen_callee_421647_00257ad8(object, frame.f_18[0]);
  }
  gen_callee_3403e7_002579ec(frame.f_18);
  if (((GT_LOAD_P(u8, frame.f_1c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c) + (-0xc), &frame.f_20);
  }
  return;
}
