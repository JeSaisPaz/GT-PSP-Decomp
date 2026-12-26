/* GT PSP EBOOT 0x0021dd5c - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_msoundeffect_0021dd5c(u32 value, u32 value2, s32 value3, GenObj_save_21_arg3_c8ab4e *object4)
{
  GenFrame_0021dd5c frame;
  s32 state;
  GenObj_save_21_0021dd5c_ptr *entry;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_05c07e_0021d818(&frame.f_1c, gt_ptr_from_u32(value2));
    entry = GT_LOAD_P(GenObj_save_21_0021dd5c_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a68b4);
    }
    GT_LOAD_FN(GenVfn_0021dd5c_1, GT_LOAD_P(GenVt_0021dd5c_ptr, entry->f_0)->f_c)(frame.f_18, entry);
    if (frame.f_1c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a691c);
    }
    gen_callee_871bc0_0021d5f0(gt_ptr_from_u32(frame.f_1c), GT_LOAD_P(u8, frame.f_18[0]));
    if (((GT_LOAD_P(u8, frame.f_18[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_18[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_18[0]) + (-0xc), frame.f_20);
    }
    gen_callee_5725f3_002579ec(&frame.f_1c);
  }
  return;
}
