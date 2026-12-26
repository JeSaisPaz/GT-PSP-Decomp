/* GT PSP EBOOT 0x000ca610 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float r2_rem_000ca610_op(GenObj_rem_GenObjNest_000ca610_1 *value)
{
  return GenAddF(GenMulF(GT_LOAD_P(GenObj_rem_GenObjNest_000ca610_2, value->f_4)->f_10, value->f_c), GenMulF(GT_LOAD_P(GenObj_rem_GenObjNest_000ca610_2, value->f_8)->f_10, value->f_10));
}
