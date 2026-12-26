/* GT PSP EBOOT 0x000eb9f8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000eb9f8_op(GenObj_rem_arg0_d430ba *value, u32 value2, GenObj_rem_arg2_8804c6 *object3, u32 value4)
{
  u32 word;
  value->f_c4 = value4;
  word = 0;
  value->f_10 = value2;
  if ((object3 != 0) && (GT_LOAD_P(GenObj_rem_GenObjNest_000eb9f8_1, object3->f_0) != 0))
  {
    word = GT_LOAD_P(GenObj_rem_GenObjNest_000eb9f8_1, object3->f_0)->f_8;
  }
  value->f_20 = word;
  return;
}
