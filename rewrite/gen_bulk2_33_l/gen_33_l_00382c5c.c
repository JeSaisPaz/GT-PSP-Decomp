/* GT PSP EBOOT 0x00382c5c - leaf helper */
#include "gen_bulk2_33_l.h"

GenObj_33_l_00382c5c_tmp *gen_33_l_00382c5c(GenObj_33_l_arg0_1106d6 *value)
{
  GenObj_33_l_00382c5c_tmp *entry;
  entry = GT_LOAD_P(GenObj_33_l_00382c5c_tmp, value->f_1c);
  if (entry == 0)
  {
    entry = GT_LOAD_P(GenObj_33_l_00382c5c_tmp, value->f_18);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00493dbc);
    }
    entry = GT_LOAD_P(GenObj_33_l_00382c5c_tmp, entry->f_c);
  }
  return entry;
}
