/* GT PSP EBOOT 0x0023527c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mprogress_0023527c(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_0023527c frame;
  gen_callee_007bef_002351f0(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9378);
  }
  gen_callee_cc9110_00234b14(frame.f_20[0]);
  return gen_callee_5725f3_002579ec(frame.f_20);
}
