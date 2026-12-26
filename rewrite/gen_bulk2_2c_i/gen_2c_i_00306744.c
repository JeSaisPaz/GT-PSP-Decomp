/* GT PSP EBOOT 0x00306744 - leaf helper */
#include "gen_bulk2_2c_i.h"

s64 gen_2c_i_00306744(void *object1)
{
  GenObj_2c_i_00306744_ptr *entry;
  s64 state;
  entry = gen_callee_003065f0(object1);
  if ((entry == 0) || ((state = GT_LOAD_FN(GenVfn_00306744_1, GT_LOAD_P(GenVt_00306744_ptr, entry->f_0)->f_8c)(entry, 0), state == 0)))
  {
    state = -1;
  }
  return state;
}
