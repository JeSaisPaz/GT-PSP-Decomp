/* GT PSP EBOOT 0x00065ce8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00065ce8(GenObj_front_06_arg0_da8174 *value, u32 value2)
{
  GT_LOAD_P(GenObj_front_06_GenObjNest_00065ce8_1, value->f_4)->f_4 = value2;
  gen_callee_74c0b6_fix303fbc_0006812c(((void *) GT_LOAD_P(GenObj_front_06_GenObjNest_00065ce8_1, value->f_4)) + 0x4238, 1, GT_LOAD_P(GenObj_front_06_GenObjNest_00065ce8_1, value->f_4)->f_4);
  return;
}
