/* GT PSP EBOOT 0x000ca56c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float r2_rem_000ca56c_op(GenObj_rem_GenObjNest_000ca56c_1 *value)
{
  return GenAddF(GT_LOAD_P(float, value->f_4)[0], GenMulF(GT_LOAD_P(float, value->f_4)[3] * (-0.016666668f), value->f_c));
}
