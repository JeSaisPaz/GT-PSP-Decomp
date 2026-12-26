/* GT PSP EBOOT 0x003e171c - leaf helper */
#include "gen_bulk2_3d_e.h"

void gen_3d_e_003e171c(GenObj_3d_e_arg0_dd030a *value, GenObj_3d_e_arg1_9d3597 *value2)
{
  if (((void *) value2) != (((void *) value) + 0x100))
  {
    gen_callee_001601c4(((void *) value) + 0x100, value2);
    value->f_110 = value2->f_10;
  }
  return;
}
