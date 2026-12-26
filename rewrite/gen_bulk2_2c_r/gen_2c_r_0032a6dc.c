/* GT PSP EBOOT 0x0032a6dc - leaf helper */
#include "gen_bulk2_2c_r.h"

s32 gen_2c_r_0032a6dc(void)
{
  GenFrame_0032a6dc frame;
  u32 result;
  s32 state;
  s32 state2;
  result = gen_callee_00476888();
  state = gen_callee_0032a13c(GT_STACK_KEY(frame.f_90 + 0x80));
  state2 = 0;
  if ((-1) < state)
  {
    state2 = *((s32 *) (void *) ((u8 *) gen_arrs32_00564dc0 + (state * 0xc)));
  }
  gen_callee_004768a8(result);
  if (state2 == 0)
  {
    state = gen_callee_004769e8();
    return state;
  }
  return state2;
}
