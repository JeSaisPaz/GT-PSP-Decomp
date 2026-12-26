/* GT PSP EBOOT 0x0023666c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_0023666c(GenObj_save_23_arg0_10927c *value, u32 value2)
{
  u32 result;
  if (value->f_14 != 0)
  {
    gen_callee_ea7c2a_002364cc(value->f_28, value);
    if (0.0f < value->f_28)
    {
      result = gen_callee_e93638_002b89d0(value->f_14_u32, value2, value->f_1c, value->f_24, value->f_28, value->f_20);
      value->f_18 = result;
    }
    else
    {
      result = gen_callee_178dc4_002b8990(value->f_14_u32, value2, value->f_1c, value->f_24, value->f_20);
      value->f_18 = result;
    }
  }
  return;
}
