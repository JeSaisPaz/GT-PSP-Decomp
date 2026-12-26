/* GT PSP EBOOT 0x00385e7c - leaf helper */
#include "gen_bulk2_33_p.h"

u32 gen_33_p_00385e7c(u32 value, GenObj_33_p_arg1_f7dd30 *object2, GenObj_33_p_arg2_cf1fc3 *object3)
{
  u32 result;
  GenObj_33_p_00385e7c_ptr *entry;
  GenFp_00385e7c_ptr2 word;
  entry = GT_LOAD_P(GenObj_33_p_00385e7c_ptr, object3->f_0);
  word = GT_LOAD_FN(GenFp_00385e7c_ptr2, GT_LOAD_P(GenVt_00385e7c_object2, object2->f_0)->f_84);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00494d34);
  }
  result = GT_LOAD_FN(GenVfn_00385e7c_1, GT_LOAD_P(GenVt_00385e7c_ptr, entry->f_0)->f_4c)(entry);
  (*word)(value, object2, result);
  return value;
}
