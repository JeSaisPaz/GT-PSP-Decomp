/* GT PSP EBOOT 0x00232240 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00232240(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_d37107 *object4)
{
  GenFrame_00232240 frame;
  s32 state;
  GenObj_save_23_00232240_ptr *entry;
  u32 result;
  (void) value;
  if (0 < value3)
  {
    result = 0x3f800000;
    if (value3 < 2)
    {
      entry = GT_LOAD_P(GenObj_save_23_00232240_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_save_23_00232240_ptr, object4->f_4);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a8eb8);
        state = 0;
      }
      else
      {
        state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00232240_ptr, entry->f_0);
      }
      result = gt_fpu_bits(GT_LOAD_FN(GenVfn_00232240_1, GT_LOAD_P(GenVt_00232240_ptr, entry->f_0)->f_54)(entry));
      entry = GT_LOAD_P(GenObj_save_23_00232240_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8eb8);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00232240_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_00232240_2, GT_LOAD_P(GenVt_00232240_ptr, entry->f_0)->f_c)(frame.f_28, entry);
    gen_callee_1fdf6a_002314ec(&frame.f_2c, value2);
    if (frame.f_2c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8f04);
    }
    gen_callee_23a4b3_00230fb8(gt_fpu_from_bits(result), frame.f_2c, GT_LOAD_P(u8, frame.f_28[0]));
    gen_callee_5725f3_002579ec(&frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), frame.f_30);
    }
  }
  return;
}
