/* GT PSP EBOOT 0x0032b808 - leaf helper */
#include "gen_bulk2_2c_r.h"

void gen_2c_r_0032b808(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_data_00565164 = gen_callee_0032b17c(0x1800, 1);
  }
  return;
}
