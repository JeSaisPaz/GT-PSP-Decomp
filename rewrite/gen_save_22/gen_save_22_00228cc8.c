/* GT PSP EBOOT 0x00228cc8 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00228cc8(u32 *object, s32 value2, GenObj_save_22_arg2_d3a657 *object3)
{
  GenFrame_00228cc8 frame;
  s32 state;
  GenObj_save_22_00228cc8_ptr *entry;
  float fvalue;
  if (0 < value2)
  {
    entry = GT_LOAD_P(GenObj_save_22_00228cc8_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8140);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00228cc8_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_00228cc8_1, GT_LOAD_P(GenVt_00228cc8_ptr, entry->f_0)->f_c)(&frame.f_58, entry);
    fvalue = GenBitsF32((u32) 0);
    if (1 < value2)
    {
      entry = GT_LOAD_P(GenObj_save_22_00228cc8_ptr, object3->f_4);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8140);
        state = 0;
      }
      else
      {
        state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00228cc8_ptr, entry->f_0);
      }
      fvalue = GT_LOAD_FN(GenVfn_00228cc8_2, GT_LOAD_P(GenVt_00228cc8_ptr, entry->f_0)->f_54)(entry);
    }
    gen_callee_848597_004164b8(fvalue, frame.f_54, GT_LOAD_P(u8, frame.f_58));
    fvalue = gen_callee_36dbf4_0041613c(frame.f_54);
    gen_callee_f5f38f_0041639c(frame.f_54);
    gen_callee_b1b8e1_00283eec(&frame.f_5c, fvalue);
    if (object != (&frame.f_5c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_5c);
    }
    gen_callee_3403e7_002579ec(&frame.f_5c);
    if (((GT_LOAD_P(u8, frame.f_58) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_58) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_58) + (-0xc), frame.f_60);
    }
  }
  return;
}
