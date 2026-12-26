/* GT PSP EBOOT 0x00384858 - leaf helper */
#include "gen_bulk2_33_o.h"

GenObj_33_o_00384858_tmp *gen_33_o_00384858(GenObj_33_o_arg0_098194 *value)
{
  GenObj_33_o_00384858_tmp *entry;
  entry = GT_LOAD_P(GenObj_33_o_00384858_tmp, value->f_20);
  if ((entry == 0) || (entry->f_4 == 0))
  {
    entry = 0;
  }
  return entry;
}
