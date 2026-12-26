/* GT PSP EBOOT 0x002e449c - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e449c(GenObj_2c_e_arg0_2fd3e3 *value)
{
  GenObj_2c_e_002e449c_tmp *entry;
  entry = GT_LOAD_P(GenObj_2c_e_002e449c_tmp, value->f_1c);
  if (entry->f_8 < 0)
  {
    entry = 0;
  }
  while (entry != 0)
  {
    entry = GT_LOAD_P(GenObj_2c_e_002e449c_tmp, entry->f_4);
    if (entry->f_8 < 0)
    {
      entry = 0;
    }
  }

  return;
}
