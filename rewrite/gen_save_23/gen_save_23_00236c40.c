/* GT PSP EBOOT 0x00236c40 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00236c40(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_332cc3 *object4)
{
  GenFrame_00236c40 frame;
  GenObj_save_23_00236c40_ptr *entry;
  float fvalue;
  (void) value;
  fvalue = GenBitsF32((u32) 0);
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_save_23_00236c40_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9518);
    }
    fvalue = GT_LOAD_FN(GenVfn_00236c40_1, GT_LOAD_P(GenVt_00236c40_ptr, entry->f_0)->f_54)(entry);
  }
  gen_callee_f3d7f4_002369d0(frame.f_30, value2);
  if (frame.f_30[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9544);
  }
  gen_callee_645303_002364cc(fvalue, frame.f_30[0]);
  return gen_callee_5725f3_002579ec(frame.f_30);
}
