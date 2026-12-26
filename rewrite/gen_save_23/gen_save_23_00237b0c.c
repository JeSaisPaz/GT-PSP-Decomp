/* GT PSP EBOOT 0x00237b0c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00237b0c(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_79bf76 *object4)
{
  GenFrame_00237b0c frame;
  s32 state;
  GenObj_save_23_00237b0c_ptr *entry;
  (void) value;
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_save_23_00237b0c_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9518);
    }
    GT_LOAD_FN(GenVfn_00237b0c_1, GT_LOAD_P(GenVt_00237b0c_ptr, entry->f_0)->f_c)(frame.f_18, entry);
    gen_callee_f3d7f4_002369d0(&frame.f_1c, value2);
    if (frame.f_1c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9544);
    }
    gen_callee_142d49_00236398(frame.f_1c, GT_LOAD_P(u8, frame.f_18[0]));
    gen_callee_5725f3_002579ec(&frame.f_1c);
    if (((GT_LOAD_P(u8, frame.f_18[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_18[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_18[0]) + (-0xc), frame.f_20);
    }
  }
  return;
}
