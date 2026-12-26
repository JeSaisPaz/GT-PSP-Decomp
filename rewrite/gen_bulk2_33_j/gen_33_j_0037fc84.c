/* GT PSP EBOOT 0x0037fc84 - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0037fc84(u32 value, u32 value2, u32 value3)
{
  u32 result;
  result = 0x80420100;
  if (gen_data_005700f8 != 0)
  {
    result = 0x80420005;
    if ((value != 0) && ((result = 0x80420005, (value & 0x3f) == 0)))
    {
      result = gen_callee_00477058(gen_arru8_00570100, value, value2, value3);
    }
  }
  return result;
}
