/* GT PSP EBOOT 0x003271d0 - leaf helper */
#include "gen_bulk2_2c_q.h"

void gen_2c_q_003271d0(u32 value, u32 value2)
{
  GenObj_2c_q_003271d0_ptr *entry;
  entry = gen_callee_00327118(value);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_003271d0_1, GT_LOAD_P(GenVt_003271d0_ptr, entry->f_0)->f_1c)(entry, value, value2);
  return;
}
