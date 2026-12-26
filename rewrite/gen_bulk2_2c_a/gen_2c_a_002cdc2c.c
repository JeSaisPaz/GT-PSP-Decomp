/* GT PSP EBOOT 0x002cdc2c - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cdc2c(float fvalue, GenObj_2c_a_arg1_23ff95 *value2)
{
  float fvalue2;
  fvalue2 = (fvalue * (-0.008726646f)) + 3.1415927f;
  if (fvalue2 < 0.0f)
  {
    fvalue2 = 0.0f;
  }
  else
    if (3.1415927f <= fvalue2)
  {
    fvalue2 = 3.1415927f;
  }
  value2->f_68 = fvalue2;
  return;
}
