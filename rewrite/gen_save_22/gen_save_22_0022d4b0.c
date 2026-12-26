/* GT PSP EBOOT 0x0022d4b0 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_0022d4b0(u32 *object)
{
  GenFrame_0022d4b0 frame;
  s32 state;
  state = gen_callee_7b8b3a_0032db3c(gen_arrs32_00565170, frame.f_9c, 0x80);
  if (state == 0)
  {
    gen_callee_fedb89_00381eb8(&frame.f_ac, gen_arru8_0048a67c, &frame.f_ae);
    gen_callee_90caa8_002692d4(&frame.f_a8, &frame.f_ac);
    if (object != (&frame.f_a8))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_a8);
    }
    gen_callee_3403e7_002579ec(&frame.f_a8);
    if (((GT_LOAD_P(u8, frame.f_ac) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_ac) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_ac) + (-0xc), &frame.f_b0);
    }
  }
  else
  {
    gen_callee_fedb89_00381eb8(&frame.f_a4, frame.f_9c, &frame.f_ad);
    gen_callee_90caa8_002692d4(&frame.f_a0, &frame.f_a4);
    if (object != (&frame.f_a0))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_a0);
    }
    gen_callee_3403e7_002579ec(&frame.f_a0);
    if (((GT_LOAD_P(u8, frame.f_a4) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_a4) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_a4) + (-0xc), &frame.f_af);
    }
  }
  return;
}
