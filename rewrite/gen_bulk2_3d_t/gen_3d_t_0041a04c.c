/* GT PSP EBOOT 0x0041a04c - leaf helper */
#include "gen_bulk2_3d_t.h"

void gen_3d_t_0041a04c(GenObj_3d_t_arg0_9a9f66 *value, GenObj_3d_t_arg1_e95d1c *object2)
{
  u16 result;
  GenObj_3d_t_0041a04c_ptr *entry;
  entry = GT_LOAD_P(GenObj_3d_t_0041a04c_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ab6d0);
  }
  result = GT_LOAD_FN(GenVfn_0041a04c_1, GT_LOAD_P(GenVt_0041a04c_ptr, entry->f_0)->f_38)(entry);
  value->f_14 = result;
  return;
}
