/* GT PSP EBOOT 0x002df568 - leaf helper */
#include "gen_bulk2_2c_d.h"

u32 gen_2c_d_002df568(GenObj_2c_d_arg0_d3961b *value)
{
  GenObj_2c_d_002df568_tmp *entry;
  GenObj_2c_d_002df568_tmp *node;
  entry = 0;
  if ((-1) < GT_LOAD_P(GenObj_2c_d_002df568_tmp, value->f_18)->f_8)
  {
    entry = GT_LOAD_P(GenObj_2c_d_002df568_tmp, value->f_18);
  }
  while (entry != 0)
  {
    node = entry;
    entry = GT_LOAD_P(GenObj_2c_d_002df568_tmp, entry->f_4);
    if (entry->f_8 < 0)
    {
      entry = 0;
    }
    gen_callee_002df4a8((void *) node);
  }

  return 1;
}
