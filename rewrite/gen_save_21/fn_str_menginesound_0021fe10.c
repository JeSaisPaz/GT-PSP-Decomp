/* GT PSP EBOOT 0x0021fe10 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_menginesound_0021fe10(u32 value, u32 value2, s32 value3, GenObj_save_21_arg3_21dff8 *object4)
{
  GenFrame_0021fe10 frame;
  u32 result;
  GenObj_save_21_0021fe10_ptr *entry;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_3864d9_0021fc8c(frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6ce0);
    }
    entry = GT_LOAD_P(GenObj_save_21_0021fe10_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6cc8);
    }
    result = GT_LOAD_FN(GenVfn_0021fe10_1, GT_LOAD_P(GenVt_0021fe10_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_9c126d_0021fa1c(frame.f_20[0], result);
    gen_callee_5725f3_002579ec(frame.f_20);
  }
  return;
}
