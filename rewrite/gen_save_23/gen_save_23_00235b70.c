/* GT PSP EBOOT 0x00235b70 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00235b70(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_00235b70 frame;
  gen_callee_9ad877_00235af0(frame.f_20, object2);
  if (GT_LOAD_P(GenObj_save_23_GenObjNest_00235b70_1, frame.f_20[0]) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9480);
  }
  gen_callee_a875ed_003304e0(((void *) GT_LOAD_P(GenObj_save_23_GenObjNest_00235b70_1, frame.f_20[0])) + 0x124);
  GT_LOAD_P(GenObj_save_23_GenObjNest_00235b70_1, frame.f_20[0])->f_20 = 0;
  GT_LOAD_P(GenObj_save_23_GenObjNest_00235b70_1, frame.f_20[0])->f_18 = 0;
  GT_LOAD_P(GenObj_save_23_GenObjNest_00235b70_1, frame.f_20[0])->f_1c = 0;
  gen_callee_bdf83c_0033057c(((void *) GT_LOAD_P(GenObj_save_23_GenObjNest_00235b70_1, frame.f_20[0])) + 0x124);
  return gen_callee_3403e7_002579ec(frame.f_20);
}
