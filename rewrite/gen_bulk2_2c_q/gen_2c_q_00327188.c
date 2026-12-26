/* GT PSP EBOOT 0x00327188 - leaf helper */
#include "gen_bulk2_2c_q.h"

void gen_2c_q_00327188(u32 value)
{
  GenObj_2c_q_00327188_ptr *entry;
  entry = gen_callee_00327118(value);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_00327188_1, GT_LOAD_P(GenVt_00327188_ptr, entry->f_0)->f_18)(entry, value);
  return;
}
