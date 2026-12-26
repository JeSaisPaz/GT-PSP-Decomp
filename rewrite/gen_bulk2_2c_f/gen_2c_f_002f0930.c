/* GT PSP EBOOT 0x002f0930 - leaf helper */
#include "gen_bulk2_2c_f.h"

float gen_2c_f_002f0930(GenObj_2c_f_arg0_75f76d *value)
{
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  fvalue2 = value->f_24 - 1.0f;
  fvalue3 = value->f_14;
  fvalue = (float) gen_callee_00361f0c((value->f_24 + 1.0f) / fvalue3);
  fvalue4 = (float) gen_callee_00361f0c(fvalue2 / fvalue3);
  return (__builtin_fabsf(fvalue - fvalue4) * 180.0f) / 3.1415927f;
}
