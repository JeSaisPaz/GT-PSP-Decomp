/* GT PSP EBOOT 0x0032c110 - leaf helper */
#include "gen_bulk2_2c_r.h"

void gen_2c_r_0032c110(GenObj_2c_r_arg0_a688d6 *value)
{
  u32 result;
  void *handle;
  u32 result2;
  if ((-1) < value->f_c)
  {
    gen_callee_00476e78(value->f_c);
    result = gen_callee_0032a0b0();
    handle = gen_callee_00331214();
    gen_callee_003304e0(handle);
    gen_callee_00476eb8(value->f_c_u32);
    if (value->f_964c == 0)
    {
      result2 = gen_callee_0032b17c(0x4c00, 0);
      value->f_964c_u32 = result2;
      gen_callee_00331238(0);
    }
    gen_callee_0033057c(handle);
    gen_callee_0032a0a4(result);
    value->f_c_u32 = 0xffffffff;
  }
  return;
}
