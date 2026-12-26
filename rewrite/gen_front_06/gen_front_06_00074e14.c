/* GT PSP EBOOT 0x00074e14 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00074e14(void *value, u32 value2)
{
  GenFrame_00074e14 frame;
  void *handle;
  void *handle2;
  s32 state;
  s32 state2;
  s32 state3;
  s32 state4;
  gen_callee_8f6f21_002b45f0(frame.f_2c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_2c);
  handle2 = gen_callee_638d9f_002b456c(frame.f_2c);
  if ((((0 < frame.f_24) && ((state = gen_callee_d6a801_0024d7a4(handle), (-1) < state))) && ((state2 = gen_callee_8495db_000716f0(value, 0, handle2), state2 != 0))) && ((state4 = gen_callee_35e578_000669a0(state2, 5), state4 != 0)))
  {
    gen_callee_0a3b0a_0006b8ac(state4, state);
  }
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00571298) && ((state3 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state3 < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
  }
  return;
}
