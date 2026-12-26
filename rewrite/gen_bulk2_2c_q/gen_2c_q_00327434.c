/* GT PSP EBOOT 0x00327434 - leaf helper */
#include "gen_bulk2_2c_q.h"

void gen_2c_q_00327434(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00324d34(gen_arru8_00564cc8);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00324be0(gen_arru8_00564cc8);
    return;
  }
  return;
}
