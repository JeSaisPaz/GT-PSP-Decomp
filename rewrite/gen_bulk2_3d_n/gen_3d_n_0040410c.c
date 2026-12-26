/* GT PSP EBOOT 0x0040410c - leaf helper */
#include "gen_bulk2_3d_n.h"

void gen_3d_n_0040410c(GenObj_3d_n_arg0_bbed82 *value, GenObj_3d_n_arg1_9d3597 *value2)
{
  if (((void *) (((void *) value) + 0x1c0)) != value2)
  {
    gen_callee2_001601c4(((void *) value) + 0x1c0, value2);
    value->f_1d0 = value2->f_10;
  }
  return;
}
