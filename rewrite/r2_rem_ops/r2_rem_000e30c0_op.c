/* GT PSP EBOOT 0x000e30c0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000e30c0_op(GenObj_rem_GenObjNest_000e30c0_1 *value)
{
  u32 result;
  if (value->f_8 == 0)
  {
    return 0xffffffff;
  }
  result = gen_callee_000d76e4(value->f_8, value->f_4);
  return result;
}
