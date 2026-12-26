/* GT PSP EBOOT 0x003803f8 - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_003803f8(void)
{
  u32 result;
  result = 0x80420100;
  if (gen_data_005700f8 == 1)
  {
    result = gen_callee_004770d8(gen_arru8_00570100);
  }
  return result;
}
