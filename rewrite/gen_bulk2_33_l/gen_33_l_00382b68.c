/* GT PSP EBOOT 0x00382b68 - leaf helper */
#include "gen_bulk2_33_l.h"

void gen_33_l_00382b68(GenObj_33_l_arg0_4a082b *value, GenObj_33_l_arg1_dc1fb1 *object2)
{
  u32 result;
  GenObj_33_l_00382b68_ptr *entry;
  entry = GT_LOAD_P(GenObj_33_l_00382b68_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00493da8);
  }
  result = GT_LOAD_FN(GenVfn_00382b68_1, GT_LOAD_P(GenVt_00382b68_ptr, entry->f_0)->f_3c)(entry);
  value->f_14 = result;
  return;
}
