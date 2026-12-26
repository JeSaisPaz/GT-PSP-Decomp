/* GT PSP EBOOT 0x002dccd8 - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002dccd8(u32 value, u32 value2)
{
  GenObj_2c_d_002dccd8_tmp *entry;
  entry = gen_callee3_002d9cd4(value, 0);
  if ((entry != 0) && (entry->f_d0 != 0))
  {
    gen_callee_002d5a04(0, 0, entry->f_d0, value, value2);
  }
  return;
}
