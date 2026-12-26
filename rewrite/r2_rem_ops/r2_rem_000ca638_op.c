/* GT PSP EBOOT 0x000ca638 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000ca638_op(GenObj_rem_GenObjNest_000ca638_1 *value)
{
  return (u8) (GT_LOAD_P(GenObj_rem_GenObjNest_000ca638_2, value->f_8)->f_20);
}
