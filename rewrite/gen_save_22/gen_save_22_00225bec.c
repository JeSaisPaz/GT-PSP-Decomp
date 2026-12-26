/* GT PSP EBOOT 0x00225bec - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00225bec(u32 *object)
{
  GenFrame_00225bec frame;
  u32 result;
  s32 state;
  result = gen_callee_0ed667_00329e38(frame.f_114, 0x100);
  gen_callee_d63559_00381eb8(&frame.f_11c, result, frame.f_11f);
  gen_callee_90caa8_002692d4(&frame.f_118, &frame.f_11c);
  if (object != (&frame.f_118))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_118);
  }
  gen_callee_3403e7_002579ec(&frame.f_118);
  if (((GT_LOAD_P(u8, frame.f_11c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_11c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_11c) + (-0xc), &frame.f_120);
  }
  return;
}
