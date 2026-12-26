/* GT PSP EBOOT 0x00236d70 - leaf helper */
#include "gen_save_23.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00236d70(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_96b0e5 *object4)
{
  GenFrame_00236d70 frame;
  GenObj_save_23_00236d70_ptr *entry;
  u32 result;
  (void) value;
  result = 0x40400000;
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_save_23_00236d70_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9518);
    }
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_00236d70_1, GT_LOAD_P(GenVt_00236d70_ptr, entry->f_0)->f_54)(entry));
  }
  gen_callee_f3d7f4_002369d0(frame.f_30, value2);
  if (frame.f_30[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9544);
  }
  gen_callee_345a97_00236480(gt_fpu_from_bits(result), frame.f_30[0]);
  return gen_callee_5725f3_002579ec(frame.f_30);
}
