/* GT PSP EBOOT 0x00330584 - leaf helper */
#include "gen_bulk2_2c_s.h"

void gen_2c_s_00330584(GenObj_2c_s_arg0_fab794 *value)
{
  s32 state;
  u32 result;
  result = value->f_20;
  state = value->f_24 + (-1);
  value->f_24 = state;
  gen_callee_0033057c(value);
  if (state == 0)
  {
    gen_callee_0032a0a4(result);
    return;
  }
  return;
}
