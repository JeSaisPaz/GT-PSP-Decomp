/* GT PSP EBOOT 0x002cdf48 - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cdf48(GenObj_2c_a_arg0_bd0f06 *value)
{
  if (value->f_5a == '\0')
  {
    value->f_5a_u8 = 1;
    value->f_59 = value->f_59 | 1;
  }
  if ((value->f_4c == 0.0f) || (value->f_78 == 0))
  {
    return;
  }
  gen_callee_002cde98(value->f_78, value);
  return;
}
