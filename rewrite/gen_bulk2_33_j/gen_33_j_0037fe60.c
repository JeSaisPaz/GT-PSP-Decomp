/* GT PSP EBOOT 0x0037fe60 - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0037fe60(u32 value, u32 value2)
{
  u32 result;
  result = 0x80420100;
  if (gen_data_005700f8 != 0)
  {
    result = 0x80420010;
    if (value < 0x20)
    {
      result = gen_callee_00477080(gen_arru8_00570100, 1 << (value & 0x1f), value2);
    }
  }
  return result;
}
