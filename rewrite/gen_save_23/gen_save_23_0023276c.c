/* GT PSP EBOOT 0x0023276c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_0023276c(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_51738c *object4)
{
  GenFrame_0023276c frame;
  s32 state;
  GenObj_save_23_0023276c_ptr *entry;
  (void) value;
  gen_callee_6a1dc6_002314ec(frame.f_34, gt_ptr_from_u32(value2));
  if (value3 < 1)
  {
    gen_callee_1fdf6a_002314ec(&frame.f_3c, value2);
    if (frame.f_3c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8f04);
    }
    gen_callee_693b59_00231160(frame.f_3c, gen_arru8_004a9024);
    gen_callee_5725f3_002579ec(&frame.f_3c);
  }
  else
  {
    entry = GT_LOAD_P(GenObj_save_23_0023276c_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8eb8);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0023276c_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_0023276c_1, GT_LOAD_P(GenVt_0023276c_ptr, entry->f_0)->f_c)(frame.f_30, entry);
    gen_callee_1fdf6a_002314ec(&frame.f_38, value2);
    if (frame.f_38 == 0)
    {
      gen_callee_579d10_00257b7c(gen_str_004a8f04, GT_LOAD_P(u8, frame.f_30[0]));
    }
    gen_callee_693b59_00231160(frame.f_38, GT_LOAD_P(u8, frame.f_30[0]));
    gen_callee_5725f3_002579ec(&frame.f_38);
    if (((GT_LOAD_P(u8, frame.f_30[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_30[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_30[0]) + (-0xc), frame.f_40);
    }
  }
  return gen_callee_3403e7_002579ec(frame.f_34);
}
