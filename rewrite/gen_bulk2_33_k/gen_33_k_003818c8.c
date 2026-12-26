/* GT PSP EBOOT 0x003818c8 - leaf helper */
#include "gen_bulk2_33_k.h"

u32 gen_33_k_003818c8(u32 value, GenObj_33_k_arg1_2224d0 *object2, GenObj_33_k_arg2_76ed67 *object3)
{
  u32 result;
  GenObj_33_k_003818c8_ptr *entry;
  GenFp_003818c8_ptr2 word;
  entry = GT_LOAD_P(GenObj_33_k_003818c8_ptr, object3->f_0);
  word = GT_LOAD_FN(GenFp_003818c8_ptr2, GT_LOAD_P(GenVt_003818c8_object2, object2->f_0)->f_84);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00493ba4);
  }
  result = GT_LOAD_FN(GenVfn_003818c8_1, GT_LOAD_P(GenVt_003818c8_ptr, entry->f_0)->f_4c)(entry);
  (*word)(value, object2, result);
  return value;
}
