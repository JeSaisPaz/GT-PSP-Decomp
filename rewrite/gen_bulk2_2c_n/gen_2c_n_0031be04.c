/* GT PSP EBOOT 0x0031be04 - leaf helper */
#include "gen_bulk2_2c_n.h"

s32 gen_2c_n_0031be04(GenObj_2c_n_arg0_bd4cc2 *value)
{
  s32 state;
  state = value->f_8;
  if (state != 0)
  {
    gen_callee2_0031bc48(value, state);
  }
  return state;
}
