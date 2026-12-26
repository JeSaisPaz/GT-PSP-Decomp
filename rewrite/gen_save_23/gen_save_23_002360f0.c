/* GT PSP EBOOT 0x002360f0 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002360f0(u32 *object, void *object2)
{
  GenFrame_002360f0 frame;
  s32 result;
  s32 state;
  gen_callee_9ad877_00235af0(&frame.f_134, object2);
  if (frame.f_134 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9480);
  }
  result = gen_callee_d4cf54_00235be0(frame.f_134, frame.f_130, 0x100);
  gen_callee_5725f3_002579ec(&frame.f_134);
  frame.f_130[result] = 0;
  gen_callee_fedb89_00381eb8(&frame.f_13c, frame.f_130, frame.f_13f);
  gen_callee_90caa8_002692d4(&frame.f_138, &frame.f_13c);
  if (object != (&frame.f_138))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_138);
  }
  gen_callee_3403e7_002579ec(&frame.f_138);
  if (((GT_LOAD_P(u8, frame.f_13c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_13c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_13c) + (-0xc), &frame.f_140);
  }
  return;
}
