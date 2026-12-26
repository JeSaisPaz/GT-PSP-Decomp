/* GT PSP EBOOT 0x002225f8 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_002225f8(u32 *object, s32 value2, GenObj_save_22_arg2_e5692a *object3)
{
  GenFrame_002225f8 frame;
  void *handle;
  s32 state;
  GenObj_save_22_002225f8_ptr *entry;
  float fvalue;
  if (0 < value2)
  {
    entry = GT_LOAD_P(GenObj_save_22_002225f8_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6fbc);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_002225f8_ptr, entry->f_0);
    }
    fvalue = (float) GT_LOAD_FN(GenVfn_002225f8_1, GT_LOAD_P(GenVt_002225f8_ptr, entry->f_0)->f_54)(entry);
    if (gen_data_0056550c != 0)
    {
      fvalue = (float) gen_callee_672e5d_00344eac(GenMulF(fvalue, 0.2777778f), gen_arrs32_0056550c);
    }
    handle = gen_callee_716329_00344bfc(gen_arrs32_0056550c);
    gen_callee_bb79cb_00333640(frame.f_b4, gen_arru8_004a7284, (s32) GenAddF(GenMulF(fvalue, 10.0f), 0.5f), handle);
    gen_callee_fedb89_00381eb8(&frame.f_bc, frame.f_b4, frame.f_bf);
    gen_callee_90caa8_002692d4(&frame.f_b8, &frame.f_bc);
    if (object != (&frame.f_b8))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_b8);
    }
    gen_callee_3403e7_002579ec(&frame.f_b8);
    if (((GT_LOAD_P(u8, frame.f_bc) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_bc) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_bc) + (-0xc), &frame.f_c0);
    }
  }
  return;
}
