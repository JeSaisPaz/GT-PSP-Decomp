/* GT PSP EBOOT 0x0041bf18 - leaf helper */
#include "gen_bulk2_3d_v.h"

void gen_3d_v_0041bf18(GenObj_3d_v_arg0_eb81e9 *value, GenObj_3d_v_arg1_a61902 *object2)
{
  GenObj_3d_v_0041bf18_ptr *entry;
  u64 result;
  entry = GT_LOAD_P(GenObj_3d_v_0041bf18_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ac284);
  }
  result = GT_LOAD_FN(GenVfn_0041bf18_1, GT_LOAD_P(GenVt_0041bf18_ptr, entry->f_0)->f_58)(entry);
  value->f_18 = result;
  return;
}
