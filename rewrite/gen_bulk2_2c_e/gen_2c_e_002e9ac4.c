/* GT PSP EBOOT 0x002e9ac4 - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e9ac4(u32 value)
{
  GenObj_2c_e_002e9ac4_tmp *entry;
  entry = gen_callee_002e9a20(value, gen_arru8_0048e350);
  if (entry != 0)
  {
    entry->f_3a = 1;
  }
  return;
}
