/* GT PSP EBOOT 0x00308380 - leaf helper */
#include "gen_bulk2_2c_i.h"

void gen_2c_i_00308380(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00330da8(gen_arru32_00543454);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00330da0(gen_arru8_00543454);
    return;
  }
  return;
}
