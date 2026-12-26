/* GT PSP EBOOT 0x002319dc - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_002319dc(void *value, void *object2)
{
  GenFrame_002319dc frame;
  gen_callee_6a1dc6_002314ec(frame.f_20, object2);
  if (GT_LOAD_P(GenObj_save_23_GenObjNest_002319dc_1, frame.f_20[0]) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8f04);
  }
  if (value != (((void *) GT_LOAD_P(GenObj_save_23_GenObjNest_002319dc_1, frame.f_20[0])) + 0x18))
  {
    gen_callee_10fe37_00257ad8(value, GT_LOAD_P(GenObj_save_23_GenObjNest_002319dc_1, frame.f_20[0])->f_18);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
