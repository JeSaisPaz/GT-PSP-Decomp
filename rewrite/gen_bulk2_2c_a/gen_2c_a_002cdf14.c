/* GT PSP EBOOT 0x002cdf14 - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cdf14(float fvalue, GenObj_2c_a_arg1_d602ea *value2)
{
  value2->f_4c = fvalue;
  if ((fvalue == 0.0f) || (value2->f_78 == 0))
  {
    return;
  }
  gen_callee_002cde98(value2->f_78, value2);
  return;
}
