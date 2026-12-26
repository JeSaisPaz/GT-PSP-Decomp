/* GT PSP EBOOT 0x000e3154 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000e3154_op(GenObj_rem_GenObjNest_000e3154_1 *value)
{
  u32 result;
  if (value->f_8 == 0)
  {
    return 0xffffffff;
  }
  result = gen_callee_3bbdf4_000d61c8(value->f_8, value->f_4);
  return result;
}
