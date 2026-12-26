/* GT PSP EBOOT 0x00344f54 - leaf helper */
#include "gen_bulk2_33_b.h"

float gen_33_b_00344f54(float fvalue, GenObj_33_b_arg1_bd4cc2 *value2)
{
  if (value2->f_8 == 1)
  {
    fvalue = fvalue * 7.2329f;
  }
  else
    if (value2->f_8 == 2)
  {
    fvalue = fvalue * 9.8f;
  }
  return fvalue;
}
