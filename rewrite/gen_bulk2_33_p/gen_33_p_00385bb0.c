/* GT PSP EBOOT 0x00385bb0 - leaf helper */
#include "gen_bulk2_33_p.h"

void gen_33_p_00385bb0(GenObj_33_p_arg0_8b8f14 *object, GenObj_33_p_arg1_e7826f *object2, u32 value3)
{
  u32 result;
  GenObj_33_p_00385bb0_ptr *entry;
  GenFp_00385bb0_ptr2 word;
  entry = GT_LOAD_P(GenObj_33_p_00385bb0_ptr, object2->f_0);
  word = GT_LOAD_FN(GenFp_00385bb0_ptr2, GT_LOAD_P(GenVt_00385bb0_object, object->f_0)->f_88);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00494d34);
  }
  result = GT_LOAD_FN(GenVfn_00385bb0_1, GT_LOAD_P(GenVt_00385bb0_ptr, entry->f_0)->f_4c)(entry);
  (*word)(object, result, value3);
  return;
}
