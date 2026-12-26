/* GT PSP EBOOT 0x0037ffa4 - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0037ffa4(u32 value, s32 value2)
{
  u32 result;
  result = 0x80420100;
  if ((gen_data_005700f8 != 0) && ((result = 0x80420012, value2 != 0)))
  {
    result = gen_callee_004770a8(gen_arru8_00570100, value, value2);
  }
  return result;
}
