/* GT PSP EBOOT 0x0009ff70 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_front_08_0009ff70(GenObj_front_08_arg0_6216ce *value)
{
  float fvalue;
  if (value->f_18 == 0)
  {
    return 0;
  }
  fvalue = gen_callee_1f04cb_00137e10(value->f_18);
  return fvalue;
}
