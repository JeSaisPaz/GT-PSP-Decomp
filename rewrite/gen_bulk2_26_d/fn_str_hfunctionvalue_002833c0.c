/* GT PSP EBOOT 0x002833c0 - leaf helper */
#include "gen_bulk2_26_d.h"

void *fn_str_hfunctionvalue_002833c0(GenObj_26_d_arg0_fcd304 *value, u32 value2, u32 value3, u32 value4)
{
  GenObj_26_d_002833c0_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_d_002833c0_ptr, value->f_14);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad90c);
  }
  return GT_LOAD_FN(GenVfn_002833c0_1, GT_LOAD_P(GenVt_002833c0_ptr, entry->f_0)->f_34)(entry, value2, value3, value4);
}
