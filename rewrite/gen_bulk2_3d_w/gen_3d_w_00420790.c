/* GT PSP EBOOT 0x00420790 - leaf helper */
#include "gen_bulk2_3d_w.h"

void gen_3d_w_00420790(GenObj_3d_w_arg0_9a9f66 *value, GenObj_3d_w_arg1_a15167 *object2)
{
  u16 result;
  GenObj_3d_w_00420790_ptr *entry;
  entry = GT_LOAD_P(GenObj_3d_w_00420790_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ac6b8);
  }
  result = GT_LOAD_FN(GenVfn_00420790_1, GT_LOAD_P(GenVt_00420790_ptr, entry->f_0)->f_48)(entry);
  value->f_14 = result;
  return;
}
