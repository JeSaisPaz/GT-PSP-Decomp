/* GT PSP EBOOT 0x00319748 - leaf helper */
#include "gen_bulk2_2c_n.h"

void gen_2c_n_00319748(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00319dec(gen_arru32_00564a94, gen_arru8_00564aac, gen_str_004b1360, 0);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00319e1c(gen_arru8_00564a94);
    return;
  }
  return;
}
