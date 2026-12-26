/* GT PSP EBOOT 0x0032aa38 - leaf helper */
#include "gen_bulk2_2c_r.h"

void gen_2c_r_0032aa38(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00324d34(gen_arru8_005650c4);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00324be0(gen_arru8_005650c4);
    return;
  }
  return;
}
