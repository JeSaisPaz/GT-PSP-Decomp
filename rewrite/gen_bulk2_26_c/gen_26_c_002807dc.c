/* GT PSP EBOOT 0x002807dc - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_002807dc(GenObj_26_c_arg0_b717db *value)
{
  s32 state;
  GenObj_26_c_002807dc_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_c_002807dc_ptr, value->f_1c);
  if (entry != 0)
  {
    if (GT_LOAD_P(void, value->f_18) != 0)
    {
      gen_callee_002734b0(GT_LOAD_P(void, value->f_18), &value->f_1c, gen_arru8_004f3014);
      entry = GT_LOAD_P(GenObj_26_c_002807dc_ptr, value->f_1c);
    }
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ad720);
    }
    state = GT_LOAD_FN(GenVfn_002807dc_1, GT_LOAD_P(GenVt_002807dc_ptr, entry->f_0)->f_c8)(entry);
    if (state != 0)
    {
      entry = GT_LOAD_P(GenObj_26_c_002807dc_ptr, value->f_1c);
      if (entry == 0)
      {
        gen_callee_00257b7c(gen_str_004ad720);
      }
      GT_LOAD_FN(GenVfn_002807dc_2, GT_LOAD_P(GenVt_002807dc_ptr, entry->f_0)->f_20)(entry);
      return;
    }
  }
  return;
}
