/* GT PSP EBOOT 0x00385efc - leaf helper */
#include "gen_bulk2_33_p.h"

void gen_33_p_00385efc(GenObj_33_p_arg0_4a082b *value, GenObj_33_p_arg1_0dd62d *object2)
{
  u32 result;
  GenObj_33_p_00385efc_ptr *entry;
  entry = GT_LOAD_P(GenObj_33_p_00385efc_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00494d34);
  }
  result = GT_LOAD_FN(GenVfn_00385efc_1, GT_LOAD_P(GenVt_00385efc_ptr, entry->f_0)->f_4c)(entry);
  value->f_14 = result;
  return;
}
