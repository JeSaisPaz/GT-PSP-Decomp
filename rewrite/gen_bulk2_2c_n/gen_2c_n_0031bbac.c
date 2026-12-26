/* GT PSP EBOOT 0x0031bbac - leaf helper */
#include "gen_bulk2_2c_n.h"

u32 gen_2c_n_0031bbac(GenObj_2c_n_arg0_f57fbe *value, void *value2)
{
  GenObj_2c_n_0031bbac_tmp *entry;
  if (value2 != 0)
  {
    for (entry = GT_LOAD_P(GenObj_2c_n_0031bbac_tmp, value->f_4); entry != 0; entry = GT_LOAD_P(GenObj_2c_n_0031bbac_tmp, entry->f_8))
    {
      if (value2 == entry)
      {
        return 1;
      }
    }

  }
  return 0;
}
