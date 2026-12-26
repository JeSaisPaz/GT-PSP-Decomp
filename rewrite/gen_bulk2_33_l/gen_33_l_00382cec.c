/* GT PSP EBOOT 0x00382cec - leaf helper */
#include "gen_bulk2_33_l.h"

u32 gen_33_l_00382cec(GenObj_33_l_arg0_a94edb *value)
{
  GenObj_33_l_00382cec_ptr *entry;
  entry = GT_LOAD_P(GenObj_33_l_00382cec_ptr, value->f_14);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00493dc4);
  }
  return GT_LOAD_FN(GenVfn_00382cec_1, GT_LOAD_P(GenVt_00382cec_ptr, entry->f_0)->f_160)(entry);
}
