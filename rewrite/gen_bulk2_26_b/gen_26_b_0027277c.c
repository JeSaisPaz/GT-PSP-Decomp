/* GT PSP EBOOT 0x0027277c - leaf helper */
#include "gen_bulk2_26_b.h"

void gen_26_b_0027277c(GenObj_26_b_arg0_174cbf *value, void *value2)
{
  u32 result;
  s32 word;
  GenObj_26_b_0027277c_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_b_0027277c_ptr, value->f_8);
  if (entry == 0)
  {
    return;
  }
  (void) word;
  result = gen_callee_00331f60(value2);
  GT_LOAD_FN(GenVfn_0027277c_1, GT_LOAD_P(GenVt_0027277c_ptr, entry->f_0)->f_108)(entry, value2, result);
  return;
}
