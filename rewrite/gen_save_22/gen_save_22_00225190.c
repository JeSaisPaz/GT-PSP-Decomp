/* GT PSP EBOOT 0x00225190 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00225190(u32 *object, s32 value2, GenObj_save_22_arg2_89416a *object3)
{
  GenFrame_00225190 frame;
  s32 state;
  GenObj_save_22_00225190_ptr *entry;
  if (0 < value2)
  {
    entry = GT_LOAD_P(GenObj_save_22_00225190_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a754c);
      state = 0;
    }
    else
    {
      (void) state;
    }
    GT_LOAD_FN(GenVfn_00225190_1, GT_LOAD_P(GenVt_00225190_ptr, entry->f_0)->f_c)(frame.f_18, entry);
    state = gen_callee_9c2ea0_003197bc(GT_LOAD_P(u8, frame.f_18[0]));
    if (state != 0)
    {
      gen_callee_b5d1dd_0027f160(&frame.f_1c, gen_callee_381de6_003199c8(gt_u32_from_ptr(GT_LOAD_P(u8, frame.f_18[0])), 0, 0, 0));
      if (object != (&frame.f_1c))
      {
        gen_callee_a4acde_00257ad8(object, frame.f_1c);
      }
      gen_callee_3403e7_002579ec(&frame.f_1c);
    }
    if (((GT_LOAD_P(u8, frame.f_18[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_18[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_18[0]) + (-0xc), frame.f_20);
    }
  }
  return;
}
