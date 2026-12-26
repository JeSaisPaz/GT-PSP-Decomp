/* GT PSP EBOOT 0x0028183c - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_0028183c(GenObj_26_c_arg0_4a082b *value, GenObj_26_c_arg1_b42bdf *object2)
{
  u32 result;
  GenObj_26_c_0028183c_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_c_0028183c_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad81c);
  }
  result = GT_LOAD_FN(GenVfn_0028183c_1, GT_LOAD_P(GenVt_0028183c_ptr, entry->f_0)->f_3c)(entry);
  value->f_14 = result;
  return;
}
