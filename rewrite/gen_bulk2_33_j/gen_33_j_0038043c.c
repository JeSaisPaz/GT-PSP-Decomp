/* GT PSP EBOOT 0x0038043c - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0038043c(u32 value, u32 value2)
{
  u32 result;
  s32 state;
  result = 0x80420100;
  if (gen_data_005700f8 != 0)
  {
    state = -0x7fbdff00;
    if (gen_data_005700f8 == 1)
    {
      state = gen_callee_004770d8(gen_arru8_00570100);
    }
    result = 0x80420024;
    if (state != 1)
    {
      result = gen_callee_004770f0(gen_arru8_00570100, value, value2);
    }
  }
  return result;
}
