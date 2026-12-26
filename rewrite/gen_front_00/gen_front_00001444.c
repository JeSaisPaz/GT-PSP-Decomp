/* GT PSP EBOOT 0x00001444 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_00001444(u32 value)
{
  GenFrame_00001444 frame;
  s32 state;
  s32 *handle;
  s32 state2;
  state = gen_callee_00316844();
  state2 = gen_data_004de8a0;
  if (state == 0)
  {
    if (gen_data_004de8a0 == 0)
    {
      gen_callee_00257b7c(gen_str_00493bf0);
    }
    handle = gen_callee_00297d30(state2);
    state2 = *handle;
    if (state2 == 0)
    {
      gen_callee_00257b7c(gen_str_00493bf8);
    }
    gen_callee_00381eb8(frame.f_1c, value, frame.f_1f);
    gen_callee_00278194(state2, frame.f_1c);
    if (((GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state2 = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_1c[0]) + (-4), 0xffffffff), state2 < 1)))
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_1c[0]) + (-0xc), &frame.f_20);
    }
  }
  return;
}
