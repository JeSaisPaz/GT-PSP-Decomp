/* GT PSP EBOOT 0x0009c344 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_front_08_0009c344(GenObj_front_08_arg0_a4b928 *value)
{
  return GenAddF(GenMulF(value->f_10, GT_LOAD_P(GenObj_front_08_GenObjNest_0009c344_1, value->f_8)->f_84), GenMulF(value->f_14, GT_LOAD_P(GenObj_front_08_GenObjNest_0009c344_1, value->f_c)->f_84));
}
