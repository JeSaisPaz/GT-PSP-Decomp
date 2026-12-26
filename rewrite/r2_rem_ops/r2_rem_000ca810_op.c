/* GT PSP EBOOT 0x000ca810 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u64 r2_rem_000ca810_op(GenObj_rem_GenObjNest_000ca810_1 *value)
{
  return GT_LOAD_P(GenObj_rem_GenObjNest_000ca810_2, value->f_4)->f_6c0;
}
