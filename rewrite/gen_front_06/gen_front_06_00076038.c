/* GT PSP EBOOT 0x00076038 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00076038(u32 value, u32 value2)
{
  GenFrame_00076038 frame;
  void *handle;
  s32 state;
  gen_callee_8f6f21_002b45f0(frame.f_2c, value2);
  gen_callee_c06a08_002b456c(frame.f_2c);
  handle = gen_callee_638d9f_002b456c(frame.f_2c);
  gen_callee_a75f15_000717ec(value, handle);
  gen_callee_497317_00075e14(value, value2);
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
  }
  return;
}
