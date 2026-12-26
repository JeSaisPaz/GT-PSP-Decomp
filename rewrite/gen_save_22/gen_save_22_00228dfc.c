/* GT PSP EBOOT 0x00228dfc - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00228dfc(u32 *object, s32 value2, GenObj_save_22_arg2_0fa863 *object3)
{
  GenFrame_00228dfc frame;
  s32 state;
  u32 result;
  GenObj_save_22_00228dfc_ptr *entry;
  if (0 < value2)
  {
    entry = GT_LOAD_P(GenObj_save_22_00228dfc_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8140);
      state = 0;
    }
    else
    {
      (void) state;
    }
    GT_LOAD_FN(GenVfn_00228dfc_1, GT_LOAD_P(GenVt_00228dfc_ptr, entry->f_0)->f_c)(&frame.f_48, entry);
    result = 0;
    if (value2 != 1)
    {
      entry = GT_LOAD_P(GenObj_save_22_00228dfc_ptr, object3->f_4);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8140);
        state = 0;
      }
      else
      {
        (void) state;
      }
      state = GT_LOAD_FN(GenVfn_00228dfc_2, GT_LOAD_P(GenVt_00228dfc_ptr, entry->f_0)->f_3c)(entry);
      result = 1;
      if (state == 0)
      {
        result = 0;
      }
    }
    gen_callee_55827e_00416538(frame.f_44, GT_LOAD_P(u8, frame.f_48), result);
    result = gen_callee_9026f1_00415bec(frame.f_44);
    gen_callee_4c0f34_00416348(frame.f_44);
    gen_callee_be5e01_00281b1c(&frame.f_4c, result);
    if (object != (&frame.f_4c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_4c);
    }
    gen_callee_3403e7_002579ec(&frame.f_4c);
    if (((GT_LOAD_P(u8, frame.f_48) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_48) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_48) + (-0xc), frame.f_50);
    }
  }
  return;
}
