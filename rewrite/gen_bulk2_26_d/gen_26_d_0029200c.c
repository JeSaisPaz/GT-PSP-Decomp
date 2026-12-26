/* GT PSP EBOOT 0x0029200c - leaf helper */
#include "gen_bulk2_26_d.h"

void gen_26_d_0029200c(GenObj_26_d_arg0_13f2c0 *value, GenObj_26_d_arg1_1d06c9 *object2)
{
  u8 result;
  GenObj_26_d_0029200c_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_d_0029200c_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae1e8);
  }
  result = GT_LOAD_FN(GenVfn_0029200c_1, GT_LOAD_P(GenVt_0029200c_ptr, entry->f_0)->f_34)(entry);
  value->f_14 = result;
  return;
}
