/* GT PSP EBOOT 0x00385238 - leaf helper */
#include "gen_bulk2_33_o.h"

GenObj_33_o_arg2_9d3597 *gen_33_o_00385238(GenObj_33_o_arg2_9d3597 *value, void *value2, GenObj_33_o_arg2_9d3597 *value3)
{
  for (; value != value2; value = ((void *) value) + 0x20)
  {
    if (value3 != 0)
    {
      gen_callee_0016018c(value3, value);
      value3->f_10 = value->f_10;
    }
    value3 = ((void *) value3) + 0x20;
  }

  return value3;
}
