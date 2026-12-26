/* GT PSP EBOOT 0x00380270 - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_00380270(void)
{
  u32 result;
  result = 0;
  if (gen_data_005700f8 != 0)
  {
    result = gen_callee_00477068(gen_arru8_00570100);
  }
  return result;
}
