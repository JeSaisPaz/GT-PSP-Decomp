/* GT PSP EBOOT 0x0033153c - leaf helper */
#include "gen_bulk2_2c_s.h"

void gen_2c_s_0033153c(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00324dcc(gen_arru8_00565278);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00324dc4(gen_arru8_00565278);
    return;
  }
  return;
}
