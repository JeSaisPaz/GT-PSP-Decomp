/* GT PSP EBOOT 0x0032e9d8 - leaf helper */
#include "gen_bulk2_2c_s.h"

void gen_2c_s_0032e9d8(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_0032e8e8(gen_arru32_00565170);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_0032e994(gen_arru32_00565170);
    return;
  }
  return;
}
