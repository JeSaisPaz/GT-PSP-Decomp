/* GT PSP EBOOT 0x0009fb24 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_front_08_0009fb24(GenObj_front_08_arg0_6216ce *value, u32 value2)
{
  float fvalue;
  fvalue = -1.0f;
  if (value->f_18 != 0)
  {
    fvalue = (float) gen_callee_219868_00141ef8(value->f_18, value2);
    fvalue = GenDivF(fvalue, 1000.0f);
  }
  return fvalue;
}
