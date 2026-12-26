/* GT PSP EBOOT 0x00237540 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00237540(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_a9c776 *object4)
{
  GenFrame_00237540 frame;
  u8 result;
  GenObj_save_23_00237540_ptr *entry;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_f12bff_002369d0(frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9544);
    }
    entry = GT_LOAD_P(GenObj_save_23_00237540_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9518);
    }
    result = GT_LOAD_FN(GenVfn_00237540_1, GT_LOAD_P(GenVt_00237540_ptr, entry->f_0)->f_30)(entry);
    gen_callee_db11d4_00236338(gt_ptr_from_u32(frame.f_20[0]), result);
    gen_callee_5725f3_002579ec(frame.f_20);
  }
  return;
}
