/* GT PSP EBOOT 0x0038497c - leaf helper */
#include "gen_bulk2_33_o.h"

void gen_33_o_0038497c(GenObj_33_o_arg0_eb81e9 *value, GenObj_33_o_arg1_db679b *object2)
{
  GenObj_33_o_0038497c_ptr *entry;
  u64 result;
  entry = GT_LOAD_P(GenObj_33_o_0038497c_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_0049432c);
  }
  result = GT_LOAD_FN(GenVfn_0038497c_1, GT_LOAD_P(GenVt_0038497c_ptr, entry->f_0)->f_40)(entry);
  value->f_18 = result;
  return;
}
