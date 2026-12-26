/* GT PSP EBOOT 0x00228b48 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00228b48(u32 *object, s32 value2, GenObj_save_22_arg2_16d7f6 *object3)
{
  GenFrame_00228b48 frame;
  s32 state;
  s32 word;
  u32 result;
  GenObj_save_22_00228b48_ptr *entry;
  if (1 < value2)
  {
    entry = GT_LOAD_P(GenObj_save_22_00228b48_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8140);
      state = 0;
    }
    else
    {
      (void) state;
    }
    GT_LOAD_FN(GenVfn_00228b48_1, GT_LOAD_P(GenVt_00228b48_ptr, entry->f_0)->f_c)(&frame.f_58, entry);
    gen_callee_980737_00416254(frame.f_38, GT_LOAD_P(u8, frame.f_58));
    state = gen_callee_8472b8_0041618c(frame.f_38);
    gen_callee_859bbc_004162e4(frame.f_38);
    entry = GT_LOAD_P(GenObj_save_22_00228b48_ptr, object3->f_4);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8140);
      word = 0;
    }
    else
    {
      (void) word;
    }
    GT_LOAD_FN(GenVfn_00228b48_1, GT_LOAD_P(GenVt_00228b48_ptr, entry->f_0)->f_c)(&frame.f_54, entry);
    gen_callee_4357eb_0041628c(frame.f_50, GT_LOAD_P(u8, frame.f_54));
    result = gen_callee_dab3b1_004161b8(frame.f_50);
    gen_callee_2c86a2_004162f4(frame.f_50);
    if (state != 0)
    {
      gen_callee_f126fe_00240d9c(&frame.f_5c, state, result, 0);
      if (object != (&frame.f_5c))
      {
        gen_callee_a4acde_00257ad8(object, frame.f_5c);
      }
      gen_callee_3403e7_002579ec(&frame.f_5c);
    }
    if (((GT_LOAD_P(u8, frame.f_54) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_54) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_54) + (-0xc), frame.f_5f);
    }
    if (((GT_LOAD_P(u8, frame.f_58) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_58) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_58) + (-0xc), &frame.f_60);
    }
  }
  return;
}
