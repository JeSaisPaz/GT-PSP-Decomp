/* GT PSP EBOOT 0x00382dfc - leaf helper */
#include "gen_bulk2_33_l.h"

s32 gen_33_l_00382dfc(GenObj_33_l_arg0_a57bec *value)
{
  s32 result;
  GenObj_33_l_00382dfc_ptr *entry;
  s32 word;
  entry = GT_LOAD_P(GenObj_33_l_00382dfc_ptr, value->f_38);
  word = value->f_3c;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00493dc4);
  }
  result = GT_LOAD_FN(GenVfn_00382dfc_1, GT_LOAD_P(GenVt_00382dfc_ptr, entry->f_0)->f_120)(entry);
  return word * result;
}
