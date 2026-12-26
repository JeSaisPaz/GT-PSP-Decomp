/* GT PSP EBOOT 0x0037ff40 - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0037ff40(u32 value, u32 value2, u32 value3, u32 value4, u32 value5)
{
  u32 result;
  result = 0x80420100;
  if (gen_data_005700f8 != 0)
  {
    result = gen_callee2_00477050(gen_arru8_00570100, value, value2, value3, value4, value5);
  }
  return result;
}
