/* GT PSP EBOOT 0x000dc984 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000dc984_op(GenObj_rem_GenObjNest_000dc984_1 *value, u32 value2, u32 value3, void *value4, u32 value5, u32 value6)
{
  s32 state;
  u32 result;
  result = 0;
  gen_callee_003304e0(((void *) value) + 0x5e8);
  state = gen_calleefix1_000fa5b4(value->f_14, value2);
  if (((state != 0) && (value->f_5d0 != 0)) && (value->f_5d4 != 0))
  {
    result = gen_calleefix1_000f5ce4(value->f_5d4, state, value2, value3, value4, value5, value6, 1);
  }
  gen_callee_0033057c(((void *) value) + 0x5e8);
  return result;
}
