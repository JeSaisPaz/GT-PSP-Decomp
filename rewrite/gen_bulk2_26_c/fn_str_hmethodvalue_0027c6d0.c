/* GT PSP EBOOT 0x0027c6d0 - leaf helper */
#include "gen_bulk2_26_c.h"

void *fn_str_hmethodvalue_0027c6d0(GenObj_26_c_arg0_0f8d3d *value, u32 value2, u32 value3, u32 value4)
{
  GenObj_26_c_0027c6d0_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_c_0027c6d0_ptr, value->f_18);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad524);
  }
  return GT_LOAD_FN(GenVfn_0027c6d0_1, GT_LOAD_P(GenVt_0027c6d0_ptr, entry->f_0)->f_38)(entry, value2, ((void *) value) + 0x14, value3, value4);
}
