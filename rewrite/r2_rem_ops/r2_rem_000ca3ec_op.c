/* GT PSP EBOOT 0x000ca3ec - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 r2_rem_000ca3ec_op(GenObj_rem_GenObjNest_000ca3ec_1 *value)
{
  s32 word;
  word = 0;
  if (GT_LOAD_P(GenObj_rem_GenObjNest_000ca3ec_2, value->f_4) != 0)
  {
    word = (s32) GT_LOAD_P(GenObj_rem_GenObjNest_000ca3ec_2, value->f_4)->f_2c;
  }
  return word;
}
