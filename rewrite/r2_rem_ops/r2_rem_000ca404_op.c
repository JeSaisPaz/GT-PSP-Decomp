/* GT PSP EBOOT 0x000ca404 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000ca404_op(GenObj_rem_GenObjNest_000ca404_1 *value)
{
  u32 word;
  word = 0;
  if (GT_LOAD_P(GenObj_rem_GenObjNest_000ca404_2, value->f_4) != 0)
  {
    word = GT_LOAD_P(GenObj_rem_GenObjNest_000ca404_2, value->f_4)->f_18;
  }
  return word;
}
