/* GT PSP EBOOT 0x003813dc - leaf helper */
#include "gen_bulk2_33_k.h"

void *fn_str_hanydata_003813dc(GenObj_33_k_arg0_409f07 *value)
{
  GenObj_33_k_003813dc_ptr *entry;
  entry = GT_LOAD_P(GenObj_33_k_003813dc_ptr, value->f_14);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00493b80);
  }
  return GT_LOAD_FN(GenVfn_003813dc_1, GT_LOAD_P(GenVt_003813dc_ptr, entry->f_0)->f_18)(entry);
}
