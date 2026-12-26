/* GT PSP EBOOT 0x00228f30 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00228f30(u32 *object, s32 value2, GenObj_save_22_arg2_0a7200 *object3)
{
  GenFrame_00228f30 frame;
  s32 state;
  GenObj_save_22_00228f30_ptr *entry;
  if (value2 < 1)
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_save_22_00228f30_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8140);
    state = 0;
  }
  else
  {
    (void) state;
  }
  GT_LOAD_FN(GenVfn_00228f30_1, GT_LOAD_P(GenVt_00228f30_ptr, entry->f_0)->f_c)(&frame.f_34, entry);
  gen_callee_bdb7ac_0041621c(frame.f_30, GT_LOAD_P(u8, frame.f_34));
  state = gen_callee_e9be74_004160c4(frame.f_30);
  gen_callee_834d22_004162d4(frame.f_30);
  if (state != 0)
  {
    gen_callee_d63559_00381eb8(&frame.f_3c, state, frame.f_3e);
    gen_callee_90caa8_002692d4(&frame.f_38, &frame.f_3c);
    if (object != (&frame.f_38))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_38);
    }
    gen_callee_3403e7_002579ec(&frame.f_38);
    if (((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), &frame.f_3f);
    }
  }
  if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), &frame.f_40);
  }
  return;
}
