/* GT PSP EBOOT 0x0030d080 - leaf helper */
#include "gen_bulk2_2c_k.h"

s64 gen_2c_k_0030d080(u32 value)
{
  s32 state;
  GenObj_2c_k_0030d080_ptr *entry;
  GenObj_2c_k_0030d080_ptr2 *entry2;
  s64 state2;
  state2 = 0;
  gen_callee_00330888(gen_arru8_00543468);
  for (entry = GT_LOAD_P(void, gen_ptr_00543460); entry != 0; entry = GT_LOAD_P(GenObj_2c_k_0030d080_ptr, entry->f_8))
  {
    entry2 = GT_LOAD_P(GenObj_2c_k_0030d080_ptr2, entry->f_0);
    state = GT_LOAD_FN(GenVfn_0030d080_1, GT_LOAD_P(GenVt_0030d080_ptr2, entry2->f_0)->f_1c)(entry2, value);
    if ((state != 0) && ((state2 = GT_LOAD_FN(GenVfn_0030d080_2, GT_LOAD_P(GenVt_0030d080_ptr2, entry2->f_0)->f_20)(entry2), state2 != 0)))
      break;
  }

  gen_callee_00330b24(gen_arru32_00543468);
  return state2;
}
