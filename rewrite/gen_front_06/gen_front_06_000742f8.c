/* GT PSP EBOOT 0x000742f8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000742f8(void *value, u32 value2)
{
  GenFrame_000742f8 frame;
  void *handle;
  void *handle2;
  s32 state;
  u32 result;
  s32 state2;
  s32 state3;
  gen_callee_8f6f21_002b45f0(frame.f_2c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_2c);
  result = gen_callee_b9cf80_000715b4(value, handle);
  handle2 = gen_callee_638d9f_002b456c(frame.f_2c);
  if (((0 < frame.f_24) && ((state = gen_callee_d54b6a_000716f0(value, gen_tbl_0049c088, handle2), state != 0))) && ((state2 = gen_callee_35e578_000669a0(state, 2), state2 != 0)))
  {
    gen_callee_99d066_0007dd28(state2, result);
  }
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00571298) && ((state3 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state3 < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
  }
  return;
}
