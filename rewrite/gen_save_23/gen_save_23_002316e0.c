/* GT PSP EBOOT 0x002316e0 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002316e0(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_f94049 *object4)
{
  GenFrame_002316e0 frame;
  u8 result;
  GenObj_save_23_002316e0_ptr *entry;
  (void) value;
  if (value3 == 1)
  {
    entry = GT_LOAD_P(GenObj_save_23_002316e0_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8eb8);
    }
    result = GT_LOAD_FN(GenVfn_002316e0_1, GT_LOAD_P(GenVt_002316e0_ptr, entry->f_0)->f_30)(entry);
    gen_callee_1fdf6a_002314ec(frame.f_20, value2);
    if (frame.f_20[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8f04);
    }
    gen_callee_ebfb90_002312f4(frame.f_20[0], result);
    gen_callee_5725f3_002579ec(frame.f_20);
  }
  return;
}
