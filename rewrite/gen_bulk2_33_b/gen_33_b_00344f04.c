/* GT PSP EBOOT 0x00344f04 - leaf helper */
#include "gen_bulk2_33_b.h"

float gen_33_b_00344f04(float fvalue, GenObj_33_b_arg1_9266ff *value2)
{
  s32 state;
  state = value2->f_4;
  if (0 < state)
  {
    if (state < 3)
    {
      fvalue = fvalue * 0.98619f;
    }
    else
      if (state == 4)
    {
      fvalue = fvalue * 0.7355f;
    }
  }
  return fvalue;
}
