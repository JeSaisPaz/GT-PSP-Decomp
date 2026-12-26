/* GT PSP EBOOT 0x0031db10 - leaf helper */
#include "gen_bulk2_2c_o.h"

void gen_2c_o_0031db10(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_0031dca4(0);
      gen_callee_0031d928(gen_arru32_00564b74);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_0031d9d0(gen_arru32_00564b74);
    return;
  }
  return;
}
