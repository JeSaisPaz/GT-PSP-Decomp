/* GT PSP EBOOT 0x00382d30 - leaf helper */
#include "gen_bulk2_33_l.h"

u32 gen_33_l_00382d30(GenObj_33_l_arg0_d4a393 *value)
{
  GenObj_33_l_00382d30_ptr *entry;
  entry = GT_LOAD_P(GenObj_33_l_00382d30_ptr, value->f_14);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00493dc4);
  }
  return GT_LOAD_FN(GenVfn_00382d30_1, GT_LOAD_P(GenVt_00382d30_ptr, entry->f_0)->f_164)(entry);
}
