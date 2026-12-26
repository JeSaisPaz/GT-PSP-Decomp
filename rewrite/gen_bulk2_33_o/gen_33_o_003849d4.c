/* GT PSP EBOOT 0x003849d4 - leaf helper */
#include "gen_bulk2_33_o.h"
#include "../include/gt_fpu.h"

void gen_33_o_003849d4(GenObj_33_o_arg0_8ca78a *value, GenObj_33_o_arg1_4ce999 *object2)
{
  GenObj_33_o_003849d4_ptr *entry;
  u32 result;
  entry = GT_LOAD_P(GenObj_33_o_003849d4_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_0049432c);
  }
  result = gt_fpu_bits(GT_LOAD_FN(GenVfn_003849d4_1, GT_LOAD_P(GenVt_003849d4_ptr, entry->f_0)->f_54)(entry));
  value->f_14 = gt_fpu_from_bits(result);
  return;
}
