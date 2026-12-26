/* GT PSP EBOOT 0x000ca4b4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000ca4b4_op(GenObj_rem_GenObjNest_000ca4b4_1 *value)
{
  u32 word;
  word = 1;
  if ((GT_LOAD_P(GenObj_rem_GenObjNest_000ca4b4_2, value->f_4) == 0) || ((GT_LOAD_P(GenObj_rem_GenObjNest_000ca4b4_2, value->f_4)->f_34 & 0x100000) == 0))
  {
    word = 0;
  }
  return word;
}
