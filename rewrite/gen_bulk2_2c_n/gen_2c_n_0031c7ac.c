/* GT PSP EBOOT 0x0031c7ac - leaf helper */
#include "gen_bulk2_2c_n.h"

void gen_2c_n_0031c7ac(GenObj_2c_n_arg0_c7e43a *value, s32 value2, s32 value3)
{
  if (value3 < value2)
  {
    value->f_8 = value2;
    value->f_4 = value2;
    gen_callee_0031c760(value);
    return;
  }
  value->f_8 = value3;
  value->f_4 = value2;
  gen_callee_0031c760(value);
  return;
}
