/* GT PSP EBOOT 0x0009bf20 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_front_08_0009bf20(GenObj_front_08_arg0_2d0488 *value)
{
  return GenAddF(GenMulF(value->f_10, GT_LOAD_P(GenObj_front_08_GenObjNest_0009bf20_1, value->f_8)->f_70), GenMulF(value->f_14, GT_LOAD_P(GenObj_front_08_GenObjNest_0009bf20_1, value->f_c)->f_70));
}
