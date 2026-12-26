/* GT PSP EBOOT 0x0021b5d4 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_0021b5d4(u32 *object, s32 value2, GenObj_save_21_arg2_a46335 *object3)
{
  GenFrame_0021b5d4 frame;
  u32 result;
  s32 state;
  GenObj_save_21_0021b5d4_ptr *entry;
  if (value2 == 1)
  {
    entry = GT_LOAD_P(GenObj_save_21_0021b5d4_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6480);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0021b5d4_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_0021b5d4_1, GT_LOAD_P(GenVt_0021b5d4_ptr, entry->f_0)->f_c)(&frame.f_24, entry);
    result = gen_callee_e38b89_002492d4(gt_ptr_from_u32(gen_data_004f28e8), GT_LOAD_P(u8, frame.f_24), gt_ptr_from_u32(0));
    gen_callee_7fbf53_00293a6c(&frame.f_28, result);
    if (object != (&frame.f_28))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_28);
    }
    gen_callee_3403e7_002579ec(&frame.f_28);
    if (((GT_LOAD_P(u8, frame.f_24) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_24) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_24) + (-0xc), frame.f_2e);
    }
  }
  else
    if (value2 == 2)
  {
    entry = GT_LOAD_P(GenObj_save_21_0021b5d4_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6480);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0021b5d4_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_0021b5d4_1, GT_LOAD_P(GenVt_0021b5d4_ptr, entry->f_0)->f_c)(&frame.f_24, entry);
    entry = GT_LOAD_P(GenObj_save_21_0021b5d4_ptr, object3->f_4);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6480);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0021b5d4_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_0021b5d4_1, GT_LOAD_P(GenVt_0021b5d4_ptr, entry->f_0)->f_c)(frame.f_20, entry);
    result = gen_callee_b9f010_002492d4(gt_ptr_from_u32(gen_data_004f28e8), GT_LOAD_P(u8, frame.f_24), GT_LOAD_P(u8, frame.f_20[0]));
    gen_callee_7fbf53_00293a6c(&frame.f_2c, result);
    if (object != (&frame.f_2c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_2c);
    }
    gen_callee_3403e7_002579ec(&frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_20[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_20[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_20[0]) + (-0xc), &frame.f_2f);
    }
    if (((GT_LOAD_P(u8, frame.f_24) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_24) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_24) + (-0xc), &frame.f_30);
    }
  }
  return;
}
