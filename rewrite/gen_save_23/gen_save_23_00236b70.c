/* GT PSP EBOOT 0x00236b70 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00236b70(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_cfb8b9 *object4)
{
  GenFrame_00236b70 frame;
  GenObj_save_23_00236b70_ptr *entry;
  u32 result;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_f12bff_002369d0(frame.f_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_save_23_GenObjNest_00236b70_1, frame.f_20[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9544);
    }
    entry = GT_LOAD_P(GenObj_save_23_00236b70_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9518);
    }
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_00236b70_1, GT_LOAD_P(GenVt_00236b70_ptr, entry->f_0)->f_54)(entry));
    GT_LOAD_P(GenObj_save_23_GenObjNest_00236b70_1, frame.f_20[0])->f_28 = result;
    gen_callee_3403e7_002579ec(frame.f_20);
  }
  return;
}
