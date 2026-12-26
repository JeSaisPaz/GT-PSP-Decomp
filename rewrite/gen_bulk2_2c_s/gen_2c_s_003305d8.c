/* GT PSP EBOOT 0x003305d8 - leaf helper */
#include "gen_bulk2_2c_s.h"

s32 gen_2c_s_003305d8(GenObj_2c_s_arg0_fab794 *value)
{
  u32 result;
  s32 state;
  s32 state2;
  result = gen_callee_0032a0b0();
  state = gen_callee_0033053c(value);
  if (state == 0)
  {
    gen_callee_0032a0a4(result);
  }
  else
  {
    state2 = value->f_24 + 1;
    value->f_24 = state2;
    if (state2 == 1)
    {
      value->f_20 = result;
    }
  }
  return state;
}
