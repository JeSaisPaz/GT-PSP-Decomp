/* GT PSP EBOOT 0x003846c4 - leaf helper */
#include "gen_bulk2_33_n.h"

void gen_33_n_003846c4(GenObj_33_n_arg0_dd030a *value, GenObj_33_n_arg1_9d3597 *value2)
{
  if (((void *) value2) != (((void *) value) + 0x100))
  {
    gen_callee_001601c4(((void *) value) + 0x100, value2);
    value->f_110 = value2->f_10;
  }
  return;
}
