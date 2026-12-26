/* GT PSP EBOOT 0x0023a350 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_0023a350(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_d5f561 *object4)
{
  GenFrame_0023a350 frame;
  s32 state;
  GenObj_save_23_0023a350_ptr *entry;
  (void) value;
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_save_23_0023a350_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9898);
    }
    GT_LOAD_FN(GenVfn_0023a350_1, GT_LOAD_P(GenVt_0023a350_ptr, entry->f_0)->f_c)(frame.f_18, entry);
    gen_callee_d0f1d8_002398b0(&frame.f_1c, value2);
    if (GT_LOAD_P(GenObj_save_23_GenObjNest_0023a350_1, frame.f_1c) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_004a98cc);
    }
    gen_callee_10841c_00308174(gt_ptr_from_u32(GT_LOAD_P(GenObj_save_23_GenObjNest_0023a350_1, frame.f_1c)->f_14), GT_LOAD_P(u8, frame.f_18[0]));
    gen_callee_3403e7_002579ec(&frame.f_1c);
    if (((GT_LOAD_P(u8, frame.f_18[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_18[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_18[0]) + (-0xc), frame.f_20);
    }
  }
  return;
}
