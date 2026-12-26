/* GT PSP EBOOT 0x00381948 - leaf helper */
#include "gen_bulk2_33_k.h"

void gen_33_k_00381948(GenObj_33_k_arg0_c1cbe5 *object, GenObj_33_k_arg1_96dc5d *object2, u32 value3)
{
  u32 result;
  GenObj_33_k_00381948_ptr *entry;
  GenFp_00381948_ptr2 word;
  entry = GT_LOAD_P(GenObj_33_k_00381948_ptr, object2->f_0);
  word = GT_LOAD_FN(GenFp_00381948_ptr2, GT_LOAD_P(GenVt_00381948_object, object->f_0)->f_88);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00493ba4);
  }
  result = GT_LOAD_FN(GenVfn_00381948_1, GT_LOAD_P(GenVt_00381948_ptr, entry->f_0)->f_4c)(entry);
  (*word)(object, result, value3);
  return;
}
