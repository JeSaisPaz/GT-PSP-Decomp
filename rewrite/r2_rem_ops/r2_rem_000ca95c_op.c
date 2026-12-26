/* GT PSP EBOOT 0x000ca95c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000ca95c_op(GenObj_rem_GenObjNest_000ca95c_1 *value)
{
  return (u8) (GT_LOAD_P(GenObj_rem_GenObjNest_000ca95c_2, value->f_4)->f_5b6);
}
