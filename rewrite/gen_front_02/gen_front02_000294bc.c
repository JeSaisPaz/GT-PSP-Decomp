/* GT PSP EBOOT 0x000294bc - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front02_000294bc(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_000294bc frame;
  s32 state;
  gen_callee2_00381eb8(&frame.f_2c, value3, frame.f_2f);
  gen_callee_00198764(frame.f_28, value, value2, &frame.f_2c, value4);
  gen_callee_001a5324(gt_ptr_from_u32(value), frame.f_28);
  gen_callee_002579ec(frame.f_28);
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
  }
  return;
}
