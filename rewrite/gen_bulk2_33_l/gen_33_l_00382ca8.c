/* GT PSP EBOOT 0x00382ca8 - leaf helper */
#include "gen_bulk2_33_l.h"

void *gen_33_l_00382ca8(GenObj_33_l_arg0_722e60 *value)
{
  GenObj_33_l_00382ca8_ptr *entry;
  entry = GT_LOAD_P(GenObj_33_l_00382ca8_ptr, value->f_38);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00493dc4);
  }
  return GT_LOAD_FN(GenVfn_00382ca8_1, GT_LOAD_P(GenVt_00382ca8_ptr, entry->f_0)->f_124)(entry);
}
