/* GT PSP EBOOT 0x000ca5e8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float r2_rem_000ca5e8_op(GenObj_rem_GenObjNest_000ca5e8_1 *value)
{
  return (GT_LOAD_P(GenObj_rem_GenObjNest_000ca5e8_2, value->f_4)->f_8 * value->f_c) + (GT_LOAD_P(GenObj_rem_GenObjNest_000ca5e8_2, value->f_8)->f_8 * value->f_10);
}
