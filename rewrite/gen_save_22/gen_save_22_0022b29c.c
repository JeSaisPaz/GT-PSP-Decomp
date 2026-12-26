/* GT PSP EBOOT 0x0022b29c - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_0022b29c(u32 *object)
{
  GenFrame_0022b29c frame;
  u32 result;
  s32 state;
  result = gen_callee_fde1e7_00305974(GT_LOAD_P(void, gen_ptr_004f2648));
  gen_callee_d63559_00381eb8(&frame.f_1c, result, frame.f_1f);
  gen_callee_90caa8_002692d4(frame.f_18, &frame.f_1c);
  if (object != frame.f_18)
  {
    gen_callee_421647_00257ad8(object, frame.f_18[0]);
  }
  gen_callee_3403e7_002579ec(frame.f_18);
  if (((GT_LOAD_P(u8, frame.f_1c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_1c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_1c) + (-0xc), &frame.f_20);
  }
  return;
}
