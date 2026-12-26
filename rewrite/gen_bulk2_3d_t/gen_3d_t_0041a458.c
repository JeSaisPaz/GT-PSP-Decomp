/* GT PSP EBOOT 0x0041a458 - leaf helper */
#include "gen_bulk2_3d_t.h"

void gen_3d_t_0041a458(GenObj_3d_t_arg0_13f2c0 *value, GenObj_3d_t_arg1_eff9ac *object2)
{
  u8 result;
  GenObj_3d_t_0041a458_ptr *entry;
  entry = GT_LOAD_P(GenObj_3d_t_0041a458_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004aba78);
  }
  result = GT_LOAD_FN(GenVfn_0041a458_1, GT_LOAD_P(GenVt_0041a458_ptr, entry->f_0)->f_34)(entry);
  value->f_14 = result;
  return;
}
