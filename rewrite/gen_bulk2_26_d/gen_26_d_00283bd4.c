/* GT PSP EBOOT 0x00283bd4 - leaf helper */
#include "gen_bulk2_26_d.h"

void gen_26_d_00283bd4(GenObj_26_d_arg0_4a082b *value, GenObj_26_d_arg1_5a0230 *object2)
{
  GenObj_26_d_00283bd4_ptr *entry;
  float fvalue;
  entry = GT_LOAD_P(GenObj_26_d_00283bd4_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad95c);
  }
  fvalue = GT_LOAD_FN(GenVfn_00283bd4_1, GT_LOAD_P(GenVt_00283bd4_ptr, entry->f_0)->f_54)(entry);
  value->f_14 = fvalue;
  return;
}
