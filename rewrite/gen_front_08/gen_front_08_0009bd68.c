/* GT PSP EBOOT 0x0009bd68 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_front_08_0009bd68(GenObj_front_08_arg0_f1da86 *value)
{
  return GenAddF(GenMulF(GT_LOAD_P(GenObj_front_08_GenObjNest_0009bd68_1, value->f_8)->f_44, value->f_10), GenMulF(GT_LOAD_P(GenObj_front_08_GenObjNest_0009bd68_1, value->f_c)->f_44, value->f_14));
}
