/* GT PSP EBOOT 0x002289a4 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_002289a4(u32 *object, s32 value2, GenObj_save_22_arg2_0fcc56 *object3)
{
  GenFrame_002289a4 frame;
  s32 state;
  GenObj_save_22_002289a4_ptr *entry;
  if (1 < value2)
  {
    entry = GT_LOAD_P(GenObj_save_22_002289a4_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8140);
      state = 0;
    }
    else
    {
      (void) state;
    }
    GT_LOAD_FN(GenVfn_002289a4_1, GT_LOAD_P(GenVt_002289a4_ptr, entry->f_0)->f_c)(&frame.f_44, entry);
    entry = GT_LOAD_P(GenObj_save_22_002289a4_ptr, object3->f_4);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8140);
      state = 0;
    }
    else
    {
      (void) state;
    }
    GT_LOAD_FN(GenVfn_002289a4_1, GT_LOAD_P(GenVt_002289a4_ptr, entry->f_0)->f_c)(&frame.f_40, entry);
    gen_callee_bdb7ac_0041621c(frame.f_3c, GT_LOAD_P(u8, frame.f_44));
    gen_callee_827232_004160f0(frame.f_3c, GT_LOAD_P(u8, frame.f_40));
    state = gen_callee_e9be74_004160c4(frame.f_3c);
    if (state != 0)
    {
      gen_callee_d63559_00381eb8(&frame.f_4c, state, &frame.f_4d);
      gen_callee_90caa8_002692d4(&frame.f_48, &frame.f_4c);
      if (object != (&frame.f_48))
      {
        gen_callee_a4acde_00257ad8(object, frame.f_48);
      }
      gen_callee_3403e7_002579ec(&frame.f_48);
      if (((GT_LOAD_P(u8, frame.f_4c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_4c) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_4c) + (-0xc), &frame.f_4e);
      }
    }
    gen_callee_834d22_004162d4(frame.f_3c);
    if (((GT_LOAD_P(u8, frame.f_40) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_40) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_40) + (-0xc), &frame.f_4f);
    }
    if (((GT_LOAD_P(u8, frame.f_44) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_44) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_44) + (-0xc), &frame.f_50);
    }
  }
  return;
}
