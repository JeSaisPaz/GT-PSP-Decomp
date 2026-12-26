/* GT PSP EBOOT 0x0032f8ec - leaf helper */
#include "gen_bulk2_2c_s.h"

void gen_2c_s_0032f8ec(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00330da8(gen_arru32_00565214);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00330da0(gen_arru8_00565214);
    return;
  }
  return;
}
