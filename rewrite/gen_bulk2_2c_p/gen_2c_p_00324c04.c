/* GT PSP EBOOT 0x00324c04 - leaf helper */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_00324c04(GenObj_2c_p_arg0_53516f *value)
{
  if (value->f_29 == '\0')
  {
    value->f_28 = 1;
    gen_callee_00330b2c(value);
    value->f_28 = 0;
  }
  else
  {
    value->f_29_u8 = 0;
  }
  return;
}
