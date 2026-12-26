/* GT PSP EBOOT 0x00239a14 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00239a14(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_00239a14 frame;
  gen_callee_d79b62_002398b0(frame.f_20, object2);
  if (GT_LOAD_P(GenObj_save_23_GenObjNest_00239a14_1, frame.f_20[0]) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_arru8_004a98cc);
  }
  gen_callee_14b856_fixecc83c_00239718(GT_LOAD_P(GenObj_save_23_GenObjNest_00239a14_1, frame.f_20[0])->f_14);
  return gen_callee_3403e7_002579ec(frame.f_20);
}
