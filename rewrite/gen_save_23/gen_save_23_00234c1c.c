/* GT PSP EBOOT 0x00234c1c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_save_23_00234c1c(GenObj_save_23_arg0_9aa4f9 *value)
{
  float fvalue;
  fvalue = (float) gen_callee_cf7380_00234be0(value);
  if (fvalue == value->f_d4)
  {
    fvalue = GenAddF(fvalue, 0.001f);
  }
  else
  {
    value->f_d4 = fvalue;
  }
  if (fvalue <= 1.0f)
  {
    if (fvalue < 1.0f)
    {
      gen_callee_270c40_00325034(fvalue, 0.009999999776482582f, ((void *) value) + 0x24);
      return value->f_2c;
    }
  }
  else
  {
    fvalue = 1.0f;
  }
  gen_callee_270c40_00325034(fvalue, 0.30000001192092896f, ((void *) value) + 0x24);
  return value->f_2c;
}
