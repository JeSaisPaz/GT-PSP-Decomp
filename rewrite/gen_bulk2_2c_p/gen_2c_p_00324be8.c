/* GT PSP EBOOT 0x00324be8 - leaf helper */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_00324be8(GenObj_2c_p_arg0_a6ac0c *value)
{
  if (((u8) value->f_28) == '\0')
  {
    value->f_29 = 1;
    return;
  }
  gen_callee_00330c1c(value);
  return;
}
