/* GT PSP EBOOT 0x00293790 - leaf helper */
#include "gen_bulk2_26_e.h"

void gen_26_e_00293790(GenObj_26_e_arg0_13f2c0 *value, GenObj_26_e_arg1_a1692c *object2)
{
  u8 result;
  GenObj_26_e_00293790_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_e_00293790_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae298);
  }
  result = GT_LOAD_FN(GenVfn_00293790_1, GT_LOAD_P(GenVt_00293790_ptr, entry->f_0)->f_30)(entry);
  value->f_14 = result;
  return;
}
