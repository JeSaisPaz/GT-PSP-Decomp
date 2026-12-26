/* GT PSP EBOOT 0x00072f98 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00072f98(void *value, u32 value2)
{
  GenFrame_00072f98 frame;
  s32 state;
  s32 state2;
  s32 state3;
  gen_callee_8f6f21_002b45f0(frame.f_20, value2);
  gen_callee_16cd10_000715e4(value, &frame.f_2c, frame.f_20, 3);
  if (((2 < frame.f_18) && ((state = gen_callee_418ad0_000716f0(value, gen_tbl_0049c070, gen_str_0049c074), state != 0))) && ((state2 = gen_callee_9b8d1b_000717b0(value, gen_str_0049c074), state2 != 0)))
  {
    frame.f_2c = GenNegF(frame.f_2c);
    frame.f_28 = GenNegF(frame.f_28);
    frame.f_24 = GenNegF(frame.f_24);
    gen_callee_e207c2_0006e3b8(state2, &frame.f_2c);
  }
  if (((GT_LOAD_P(u8, frame.f_20[0]) + (-0xc)) != gen_arru8_00571298) && ((state3 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_20[0]) + (-4), 0xffffffff), state3 < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_20[0]) + (-0xc), frame.f_30);
  }
  return;
}
