/* GT PSP EBOOT 0x0001cd1c - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_0001cd1c(u32 value, u32 value2)
{
  GenFrame_0001cd1c frame;
  s32 state;
  s32 state2;
  state = gen_callee_0001cb14();
  state2 = gen_callee_0001cac0();
  if (state != 0)
  {
    if (state2 != 0)
    {
      gen_callee_00381eb8(&frame.f_2c, value, frame.f_2f);
      gen_callee_00198764(frame.f_28, state, state2, &frame.f_2c, value2);
      gen_callee_001a5324(gt_ptr_from_u32((u32)state), gt_u32_from_ptr(frame.f_28));
      gen_callee2_002579ec(frame.f_28);
      if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
      }
    }
  }
  return;
}
