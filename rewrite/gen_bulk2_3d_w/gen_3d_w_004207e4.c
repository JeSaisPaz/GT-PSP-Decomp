/* GT PSP EBOOT 0x004207e4 - leaf helper */
#include "gen_bulk2_3d_w.h"

void gen_3d_w_004207e4(GenObj_3d_w_arg0_13f2c0 *value, GenObj_3d_w_arg1_1aef86 *object2)
{
  u8 result;
  GenObj_3d_w_004207e4_ptr *entry;
  entry = GT_LOAD_P(GenObj_3d_w_004207e4_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ac6b8);
  }
  result = GT_LOAD_FN(GenVfn_004207e4_1, GT_LOAD_P(GenVt_004207e4_ptr, entry->f_0)->f_44)(entry);
  value->f_14 = result;
  return;
}
