/* GT PSP EBOOT 0x00236cdc - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00236cdc(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_027bfa *object4)
{
  GenFrame_00236cdc frame;
  u8 result;
  GenObj_save_23_00236cdc_ptr *entry;
  (void) value;
  if (value3 == 1)
  {
    entry = GT_LOAD_P(GenObj_save_23_00236cdc_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9518);
    }
    result = GT_LOAD_FN(GenVfn_00236cdc_1, GT_LOAD_P(GenVt_00236cdc_ptr, entry->f_0)->f_30)(entry);
    gen_callee_f3d7f4_002369d0(frame.f_20, value2);
    if (frame.f_20[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9544);
    }
    gen_callee_17a6c3_002364a0(frame.f_20[0], result);
    gen_callee_5725f3_002579ec(frame.f_20);
  }
  return;
}
