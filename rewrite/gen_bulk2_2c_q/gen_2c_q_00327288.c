/* GT PSP EBOOT 0x00327288 - leaf helper */
#include "gen_bulk2_2c_q.h"

void gen_2c_q_00327288(u32 value, u32 value2)
{
  GenObj_2c_q_00327288_ptr *entry;
  entry = gen_callee_00327118(value);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_00327288_1, GT_LOAD_P(GenVt_00327288_ptr, entry->f_0)->f_24)(entry, value, value2);
  return;
}
