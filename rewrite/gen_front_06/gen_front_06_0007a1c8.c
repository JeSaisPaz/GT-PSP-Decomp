/* GT PSP EBOOT 0x0007a1c8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007a1c8(GenObj_front_06_arg0_29e7a3 *value, GenObj_front_06_arg1_61f7fe *value2)
{
  GT_STORE_P(value->f_4_ptr1 , value2);
  if (value2 != 0)
  {
    value->f_8 = value2->f_1c;
  }
  return;
}
