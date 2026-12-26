/* GT PSP EBOOT 0x00222124 - leaf helper */
#include "gen_sg2_b6.h"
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

void gen_sg2_b6_00222124(u32 *object)
{
  GenFrame_00222124 frame;
  s32 state;
  gen_callee_264689_fixba3769_00381eb8(&frame.f_1c, (void *) GT_LOAD_P(u8, gen_tbl_004dabf8[gen_data_0056550c]), frame.f_1f);
  gen_callee_90caa8_002692d4(frame.f_18, &frame.f_1c);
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
