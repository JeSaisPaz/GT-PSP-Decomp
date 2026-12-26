/* GT PSP EBOOT 0x00324030 - leaf helper */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_00324030(GenObj_2c_p_arg0_1e3a12 *value)
{
  if (value->f_a4 != 0)
  {
    gen_callee_00331254(value->f_a4);
    value->f_a4_u32 = 0;
  }
  return;
}
