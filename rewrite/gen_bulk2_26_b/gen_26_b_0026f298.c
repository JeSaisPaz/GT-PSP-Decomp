/* GT PSP EBOOT 0x0026f298 - leaf helper */
#include "gen_bulk2_26_b.h"

void gen_26_b_0026f298(GenObj_26_b_arg0_9a9f66 *value, GenObj_26_b_arg1_ff9cff *object2)
{
  u16 result;
  GenObj_26_b_0026f298_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_b_0026f298_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004acba8);
  }
  result = GT_LOAD_FN(GenVfn_0026f298_1, GT_LOAD_P(GenVt_0026f298_ptr, entry->f_0)->f_38)(entry);
  value->f_14 = result;
  return;
}
