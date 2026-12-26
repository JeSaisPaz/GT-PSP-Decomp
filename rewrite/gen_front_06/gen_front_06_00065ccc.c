/* GT PSP EBOOT 0x00065ccc - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00065ccc(GenObj_front_06_arg0_dc2878 *value, u32 value2)
{
  GT_LOAD_P(GenObj_front_06_GenObjNest_00065ccc_1, value->f_4)->f_0 = value2;
  gen_callee_74c0b6_fix303fbc_0006812c(((void *) GT_LOAD_P(GenObj_front_06_GenObjNest_00065ccc_1, value->f_4)) + 0x4238, 0, GT_LOAD_P(GenObj_front_06_GenObjNest_00065ccc_1, value->f_4)->f_0);
  return;
}
