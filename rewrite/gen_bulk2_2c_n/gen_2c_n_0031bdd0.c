/* GT PSP EBOOT 0x0031bdd0 - leaf helper */
#include "gen_bulk2_2c_n.h"

s32 gen_2c_n_0031bdd0(GenObj_2c_n_arg0_9266ff *value)
{
  s32 state;
  state = value->f_4;
  if (state != 0)
  {
    gen_callee2_0031bc48(value, state);
  }
  return state;
}
