/* GT PSP EBOOT 0x002e34f4 - leaf helper */
#include "gen_bulk2_2c_e.h"

u32 gen_2c_e_002e34f4(GenObj_2c_e_arg0_b45953 *value)
{
  GenObj_2c_e_002e34f4_tmp *entry;
  entry = GT_LOAD_P(GenObj_2c_e_002e34f4_tmp, value->f_1c);
  while (1)
  {
    if (entry->f_8 < 0)
    {
      entry = 0;
    }
    if (entry == 0)
      break;
    gen_callee_002e340c(entry);
    entry = GT_LOAD_P(GenObj_2c_e_002e34f4_tmp, value->f_1c);
  }

  return 1;
}
