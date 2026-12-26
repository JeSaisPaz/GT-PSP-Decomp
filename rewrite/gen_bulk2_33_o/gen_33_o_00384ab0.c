/* GT PSP EBOOT 0x00384ab0 - leaf helper */
#include "gen_bulk2_33_o.h"

void gen_33_o_00384ab0(GenObj_33_o_arg0_13f2c0 *value, GenObj_33_o_arg1_442650 *object2)
{
  s32 state;
  GenObj_33_o_00384ab0_ptr *entry;
  entry = GT_LOAD_P(GenObj_33_o_00384ab0_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00494418);
  }
  state = GT_LOAD_FN(GenVfn_00384ab0_1, GT_LOAD_P(GenVt_00384ab0_ptr, entry->f_0)->f_30)(entry);
  value->f_14 = state != 0;
  return;
}
