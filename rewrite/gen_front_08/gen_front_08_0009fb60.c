/* GT PSP EBOOT 0x0009fb60 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_front_08_0009fb60(GenObj_front_08_arg0_6216ce *value, u32 value2)
{
  float fvalue;
  if (value->f_18 == 0)
  {
    return GenBitsF32(0xbf800000);
  }
  fvalue = gen_callee_cc1c3c_00141f2c(value->f_18, value2);
  return fvalue;
}
