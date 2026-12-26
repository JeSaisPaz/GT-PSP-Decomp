/* GT PSP EBOOT 0x0032722c - leaf helper */
#include "gen_bulk2_2c_q.h"

void gen_2c_q_0032722c(u32 value, u32 value2)
{
  GenObj_2c_q_0032722c_ptr *entry;
  entry = gen_callee_00327118(value);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_0032722c_1, GT_LOAD_P(GenVt_0032722c_ptr, entry->f_0)->f_20)(entry, value, value2);
  return;
}
