/* GT PSP EBOOT 0x00237d88 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_hbinaryreader_00237d88(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_ba20ee *object4)
{
  GenFrame_00237d88 frame;
  s32 state;
  GenObj_save_23_00237d88_ptr *entry;
  (void) value;
  (void) value2;
  gen_callee_f12bff_002369d0(&frame.f_1c, gt_ptr_from_u32(value2));
  if (value3 < 1)
  {
    if (frame.f_1c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9544);
    }
    gen_callee_458d0a_0023673c(frame.f_1c, gen_arru8_004a966c, 0);
  }
  else
  {
    entry = GT_LOAD_P(GenObj_save_23_00237d88_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9518);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00237d88_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_00237d88_1, GT_LOAD_P(GenVt_00237d88_ptr, entry->f_0)->f_c)(frame.f_18, entry);
    if (frame.f_1c == 0)
    {
      gen_callee_579d10_00257b7c(gen_str_004a9544, GT_LOAD_P(u8, frame.f_18[0]));
    }
    gen_callee_458d0a_0023673c(frame.f_1c, GT_LOAD_P(u8, frame.f_18[0]), 0);
    if (((GT_LOAD_P(u8, frame.f_18[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_18[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_18[0]) + (-0xc), frame.f_20);
    }
  }
  return gen_callee_5725f3_002579ec(&frame.f_1c);
}
