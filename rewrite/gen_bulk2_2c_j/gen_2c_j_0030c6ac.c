/* GT PSP EBOOT 0x0030c6ac - leaf helper */
#include "gen_bulk2_2c_j.h"

void gen_2c_j_0030c6ac(GenObj_2c_j_arg0_f7ece2 *value)
{
  s32 state;
  GenObj_2c_j_0030c6ac_ptr *entry;
  entry = GT_LOAD_P(GenObj_2c_j_0030c6ac_ptr, value->f_54);
  if ((entry == 0) || ((state = GT_LOAD_FN(GenVfn_0030c6ac_1, GT_LOAD_P(GenVt_0030c6ac_ptr, entry->f_0)->f_8)(entry), state == 0)))
  {
    return;
  }
  gen_callee_00308290(state);
  return;
}
