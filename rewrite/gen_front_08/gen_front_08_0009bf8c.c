/* GT PSP EBOOT 0x0009bf8c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_front_08_0009bf8c(GenObj_front_08_arg0_10bb20 *value)
{
  return GenAddF(GenMulF(value->f_10, GT_LOAD_P(GenObj_front_08_GenObjNest_0009bf8c_1, value->f_8)->f_74), GenMulF(value->f_14, GT_LOAD_P(GenObj_front_08_GenObjNest_0009bf8c_1, value->f_c)->f_74));
}
