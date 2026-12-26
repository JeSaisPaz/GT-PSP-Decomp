/* GT PSP EBOOT 0x000d6680 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000d6680_op(GenObj_rem_GenObjNest_000d6680_1 *value)
{
  u32 result;
  if (value->f_154 == 0)
  {
    return 0;
  }
  result = gen_calleefix1_000f0aac(value->f_154);
  return result;
}
