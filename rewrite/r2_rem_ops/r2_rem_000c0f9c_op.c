/* GT PSP EBOOT 0x000c0f9c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float r2_rem_000c0f9c_op(GenObj_rem_arg0_9d3597 *value, s32 value2)
{
  s32 state;
  float fvalue;
  state = gen_callee_745859_fixca0342_000f6ed4(value->f_10);
  if ((value2 < 0) || (state <= value2))
  {
    return 0;
  }
  fvalue = gen_callee_28e732_fix9b244f_000f6efc(value->f_10, value2);
  return fvalue;
}
