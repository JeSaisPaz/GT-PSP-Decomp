/* GT PSP EBOOT 0x0021b7c0 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_0021b7c0(u32 *object, s32 value2, GenObj_save_21_arg2_15eb09 *object3)
{
  GenFrame_0021b7c0 frame;
  s32 state;
  GenObj_save_21_0021b7c0_ptr *entry;
  u32 result;
  u64 result2;
  if (0 < value2)
  {
    result = 0;
    if (1 < value2)
    {
      entry = GT_LOAD_P(GenObj_save_21_0021b7c0_ptr, object3->f_4);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a6480);
        state = 0;
      }
      else
      {
        state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0021b7c0_ptr, entry->f_0);
      }
      result = GT_LOAD_FN(GenVfn_0021b7c0_1, GT_LOAD_P(GenVt_0021b7c0_ptr, entry->f_0)->f_3c)(entry);
    }
    entry = GT_LOAD_P(GenObj_save_21_0021b7c0_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6480);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0021b7c0_ptr, entry->f_0);
    }
    result2 = GT_LOAD_FN(GenVfn_0021b7c0_2, GT_LOAD_P(GenVt_0021b7c0_ptr, entry->f_0)->f_40)(entry);
    gen_callee_7b4a78_002ba3a4((s32) result2, (s32) (((u64) result2) >> 0x20), 3, result, frame.f_a4, 0x80);
    gen_callee_fedb89_00381eb8(&frame.f_ac, frame.f_a4, frame.f_af);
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
  return;
}
