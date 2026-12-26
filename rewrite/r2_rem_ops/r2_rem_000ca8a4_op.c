/* GT PSP EBOOT 0x000ca8a4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000ca8a4_op(GenObj_rem_GenObjNest_000ca8a4_1 *value)
{
  return GT_LOAD_P(GenObj_rem_GenObjNest_000ca8a4_3, GT_LOAD_P(GenObj_rem_GenObjNest_000ca8a4_2, value->f_4)->f_618)->f_230;
}
