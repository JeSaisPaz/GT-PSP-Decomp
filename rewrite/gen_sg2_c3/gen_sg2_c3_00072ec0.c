/* GT PSP EBOOT 0x00072ec0 - leaf helper */
#include "gen_sg2_c3.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_c3_00072ec0(void *value, u32 value2)
{
  GenFrame_00072ec0 frame;
  void *handle;
  s32 state;
  s32 state2;
  s32 state3;
  s32 state4;
  gen_callee_8f6f21_002b45f0(frame.f_2c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_2c);
  if (((0 < frame.f_24) && ((state = gen_callee_418ad0_000716f0(value, gen_tbl_0049c070, gen_str_0049c074), state != 0))) && ((state3 = gen_callee_9b8d1b_000717b0(value, gen_str_0049c074), state3 != 0)))
  {
    state2 = gen_callee_02250e_003778c4(handle, gen_arru8_0049c07c);
    handle = (void *) 4;
    if (state2 != 0)
    {
      handle = 0;
    }
    gen_callee_026ab5_0006e3dc(state3, handle);
  }
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00571298) && ((state4 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state4 < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
  }
  return;
}
