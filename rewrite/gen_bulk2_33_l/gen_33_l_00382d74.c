/* GT PSP EBOOT 0x00382d74 - leaf helper */
#include "gen_bulk2_33_l.h"

void *gen_33_l_00382d74(GenObj_33_l_arg0_568194 *value)
{
  GenObj_33_l_00382d74_ptr *entry;
  entry = GT_LOAD_P(GenObj_33_l_00382d74_ptr, value->f_14);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00493dc4);
  }
  return GT_LOAD_FN(GenVfn_00382d74_1, GT_LOAD_P(GenVt_00382d74_ptr, entry->f_0)->f_120)(entry);
}
