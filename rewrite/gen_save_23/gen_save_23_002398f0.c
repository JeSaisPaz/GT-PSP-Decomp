/* GT PSP EBOOT 0x002398f0 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002398f0(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_002398f0 frame;
  u32 result;
  gen_callee_d79b62_002398b0(frame.f_20, object2);
  if (GT_LOAD_P(GenObj_save_23_GenObjNest_002398f0_1, frame.f_20[0]) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_arru8_004a98cc);
  }
  result = GT_LOAD_P(GenObj_save_23_GenObjNest_002398f0_1, frame.f_20[0])->f_14;
  gen_callee_3403e7_002579ec(frame.f_20);
  gen_callee_0c8457_00307120(result);
  return;
}
