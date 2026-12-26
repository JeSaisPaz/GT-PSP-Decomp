/* GT PSP EBOOT 0x0037fe24 - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0037fe24(u32 value)
{
  u32 result;
  result = 0x80420100;
  if (gen_data_005700f8 != 0)
  {
    result = gen_callee_00477098(gen_arru8_00570100, value);
  }
  return result;
}
