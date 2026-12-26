/* GT PSP EBOOT 0x0037fc2c - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0037fc2c(u32 value)
{
  u32 result;
  result = 0x80420100;
  if (gen_data_005700f8 != 0)
  {
    result = 0x80420005;
    if ((value != 0) && ((result = 0x80420005, (value & 0x3f) == 0)))
    {
      result = gen_callee_004770a0(gen_arru8_00570100, value);
    }
  }
  return result;
}
