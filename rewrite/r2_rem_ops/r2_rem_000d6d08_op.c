/* GT PSP EBOOT 0x000d6d08 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000d6d08_op(GenObj_rem_GenObjNest_000d6d08_1 *value)
{
  return GT_LOAD_P(GenObj_rem_GenObjNest_000d6d08_2, value->f_130)->f_14;
}
