/* GT PSP EBOOT 0x00094664 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00094664(GenObj_front_08_arg0_8cb2d2 *value, GenObj_front_08_arg1_9d3597 *value2)
{
  GT_STORE_P(value->f_34_ptr1 , value2);
  if (value2 != 0)
  {
    value2->f_10 = value->f_30;
  }
  return;
}
