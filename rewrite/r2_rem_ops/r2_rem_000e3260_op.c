/* GT PSP EBOOT 0x000e3260 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000e3260_op(GenObj_rem_GenObjNest_000e3260_1 *value)
{
  u32 result;
  if (value->f_8 == 0)
  {
    return 0;
  }
  result = gen_callee_12d012_000db160(value->f_8, value->f_4);
  return result;
}
