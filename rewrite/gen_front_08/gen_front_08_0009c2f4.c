/* GT PSP EBOOT 0x0009c2f4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_front_08_0009c2f4(GenObj_front_08_arg0_231ea3 *value)
{
  return GenAddF(GenMulF(value->f_10, GT_LOAD_P(GenObj_front_08_GenObjNest_0009c2f4_1, value->f_8)->f_7c), GenMulF(value->f_14, GT_LOAD_P(GenObj_front_08_GenObjNest_0009c2f4_1, value->f_c)->f_7c));
}
