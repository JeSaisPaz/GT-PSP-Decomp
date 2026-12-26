/* GT PSP EBOOT 0x000ca5c0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float r2_rem_000ca5c0_op(GenObj_rem_GenObjNest_000ca5c0_1 *value)
{
  return GenAddF(GenMulF(GT_LOAD_P(GenObj_rem_GenObjNest_000ca5c0_2, value->f_4)->f_4, value->f_c), GenMulF(GT_LOAD_P(GenObj_rem_GenObjNest_000ca5c0_2, value->f_8)->f_4, value->f_10));
}
