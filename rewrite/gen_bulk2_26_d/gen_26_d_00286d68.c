/* GT PSP EBOOT 0x00286d68 - leaf helper */
#include "gen_bulk2_26_d.h"

void gen_26_d_00286d68(GenObj_26_d_arg0_eb81e9 *value, GenObj_26_d_arg1_5cfe04 *object2)
{
  GenObj_26_d_00286d68_ptr *entry;
  u64 result;
  entry = GT_LOAD_P(GenObj_26_d_00286d68_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004adbe8);
  }
  result = GT_LOAD_FN(GenVfn_00286d68_1, GT_LOAD_P(GenVt_00286d68_ptr, entry->f_0)->f_58)(entry);
  value->f_18 = result;
  return;
}
