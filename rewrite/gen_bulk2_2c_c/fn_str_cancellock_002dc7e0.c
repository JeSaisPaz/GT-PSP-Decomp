/* GT PSP EBOOT 0x002dc7e0 - leaf helper */
#include "gen_bulk2_2c_c.h"

void fn_str_cancellock_002dc7e0(u32 value)
{
  GenObj_2c_c_002dc7e0_tmp *entry;
  entry = gen_callee_002d9cd4(value, gen_str_0048d18c);
  if (entry != 0)
  {
    entry->f_11 = entry->f_11 & 0xfe;
  }
  return;
}
