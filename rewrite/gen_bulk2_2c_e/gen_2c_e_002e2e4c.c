/* GT PSP EBOOT 0x002e2e4c - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e2e4c(GenObj_2c_e_arg0_3c1806 *value)
{
  GenObj_2c_e_002e2e4c_tmp *entry;
  entry = GT_LOAD_P(GenObj_2c_e_002e2e4c_tmp, value->f_4);
  while (1)
  {
    if (entry->f_8 < 0)
    {
      entry = 0;
    }
    if (entry == 0)
      break;
    gen_callee_002e2dcc(entry);
    entry = GT_LOAD_P(GenObj_2c_e_002e2e4c_tmp, value->f_4);
  }

  return;
}
