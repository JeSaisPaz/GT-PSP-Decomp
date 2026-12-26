/* GT PSP EBOOT 0x000737e4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000737e4(u32 value, u32 value2)
{
  GenFrame_000737e4 frame;
  void *handle;
  void *handle2;
  s32 state;
  u32 result;
  s32 state2;
  gen_callee_8f6f21_002b45f0(frame.f_2c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_2c);
  result = gen_callee_e8de76_000715b4(value, handle);
  handle2 = gen_callee_638d9f_002b456c(frame.f_2c);
  state = gen_callee_e5526b_000717b0(value, gen_str_0049c074);
  if (state != 0)
  {
    gen_callee_503442_0006f0b0(state, result, handle2);
  }
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00571298) && ((state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state2 < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
  }
  return;
}
