/* GT PSP EBOOT 0x0031e3ac - leaf helper */
#include "gen_bulk2_2c_o.h"

void gen_2c_o_0031e3ac(GenObj_2c_o_arg0_839ba7 *value, s32 value2)
{
  if (value->f_30 != 0)
  {
    gen_callee_0031e35c(value->f_30, value);
  }
  value->f_30 = value2;
  if (value2 == 0)
  {
    return;
  }
  gen_callee_0031e1b4(value2, value);
  return;
}
