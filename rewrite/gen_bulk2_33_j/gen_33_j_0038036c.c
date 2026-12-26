/* GT PSP EBOOT 0x0038036c - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0038036c(void)
{
  u32 result;
  result = 0x80420100;
  if (gen_data_005700f8 == 1)
  {
    result = gen_callee_004770b8(gen_arru8_00570100);
  }
  return result;
}
