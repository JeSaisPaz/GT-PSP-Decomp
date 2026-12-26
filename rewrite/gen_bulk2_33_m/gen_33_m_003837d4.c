/* GT PSP EBOOT 0x003837d4 - leaf helper */
#include "gen_bulk2_33_m.h"

void gen_33_m_003837d4(GenObj_33_m_arg0_eb81e9 *value, GenObj_33_m_arg1_9eb8f2 *object2)
{
  GenObj_33_m_003837d4_ptr *entry;
  u64 result;
  entry = GT_LOAD_P(GenObj_33_m_003837d4_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00493fcc);
  }
  result = GT_LOAD_FN(GenVfn_003837d4_1, GT_LOAD_P(GenVt_003837d4_ptr, entry->f_0)->f_50)(entry);
  value->f_18 = result;
  return;
}
