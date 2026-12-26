/* GT PSP EBOOT 0x003304ec - leaf helper */
#include "gen_bulk2_2c_s.h"

void gen_2c_s_003304ec(GenObj_2c_s_arg0_fab794 *value)
{
  u32 result;
  s32 state;
  result = gen_callee_0032a0b0();
  gen_callee_003304e0(value);
  state = value->f_24 + 1;
  value->f_24 = state;
  if (state == 1)
  {
    value->f_20 = result;
  }
  return;
}
