/* GT PSP EBOOT 0x0027ee68 - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_0027ee68(GenObj_26_c_arg0_eb81e9 *value, GenObj_26_c_arg1_58c986 *object2)
{
  GenObj_26_c_0027ee68_ptr *entry;
  u64 result;
  entry = GT_LOAD_P(GenObj_26_c_0027ee68_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad68c);
  }
  result = GT_LOAD_FN(GenVfn_0027ee68_1, GT_LOAD_P(GenVt_0027ee68_ptr, entry->f_0)->f_40)(entry);
  value->f_18 = result;
  return;
}
