/* GT PSP EBOOT 0x002f0b4c - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002f0b4c(float fvalue, float fvalue2, GenObj_2c_f_arg2_f8a6d4 *value3)
{
  if (fvalue == 0.0f)
  {
    if (fvalue2 == 0.0f)
    {
      return;
    }
    fvalue = (float) gen_callee2_002f09b4(value3);
  }
  else
    if (fvalue2 == 0.0f)
  {
    fvalue2 = (float) gen_callee2_002f09d0(value3);
  }
  value3->f_38 = ((fvalue2 * (-2.0f)) * fvalue) / (fvalue2 - fvalue);
  value3->f_28 = (-(fvalue2 + fvalue)) / (fvalue2 - fvalue);
  return;
}
