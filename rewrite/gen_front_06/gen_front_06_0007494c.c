/* GT PSP EBOOT 0x0007494c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007494c(void *value, u32 value2)
{
  GenFrame_0007494c frame;
  void *handle;
  s32 state;
  s32 state2;
  s32 state3;
  gen_callee_8f6f21_002b45f0(frame.f_28, value2);
  gen_callee_2bbb7e_00071658(value, &frame.f_2c, frame.f_28, 1);
  handle = gen_callee_638d9f_002b456c(frame.f_28);
  if (((0 < frame.f_20) && ((state = gen_callee_d54b6a_000716f0(value, gen_tbl_0049c088, handle), state != 0))) && ((state2 = gen_callee_35e578_000669a0(state, 2), state2 != 0)))
  {
    gen_callee_cd5623_0007dc38(state2, frame.f_2c);
  }
  if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != gen_arru8_00571298) && ((state3 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff), state3 < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), frame.f_30);
  }
  return;
}
