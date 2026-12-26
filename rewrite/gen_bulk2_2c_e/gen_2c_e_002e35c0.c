/* GT PSP EBOOT 0x002e35c0 - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e35c0(u32 value, GenObj_2c_e_arg1_133b8c *value2)
{
  GenObj_2c_e_002e35c0_tmp *entry;
  GenObj_2c_e_002e35c0_tmp *node;
  (void) value;
  if (value2 != 0)
  {
    entry = 0;
    if ((-1) < GT_LOAD_P(GenObj_2c_e_002e35c0_tmp, value2->f_4)->f_8)
    {
      entry = GT_LOAD_P(GenObj_2c_e_002e35c0_tmp, value2->f_4);
    }
    while (entry != 0)
    {
      node = entry;
      entry = GT_LOAD_P(GenObj_2c_e_002e35c0_tmp, entry->f_4);
      if (entry->f_8 < 0)
      {
        entry = 0;
      }
      gen_callee2_002e340c((void *) node);
    }

  }
  return;
}
