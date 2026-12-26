/* GT PSP EBOOT 0x00381860 - leaf helper */
#include "gen_bulk2_33_k.h"

void gen_33_k_00381860(s32 value, GenObj_33_k_arg1_68f741 *object2)
{
  GenFrame_00381860 frame;
  GenObj_33_k_00381860_ptr *entry;
  entry = GT_LOAD_P(GenObj_33_k_00381860_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_00493ba4);
  }
  GT_LOAD_FN(GenVfn_00381860_1, GT_LOAD_P(GenVt_00381860_ptr, entry->f_0)->f_5c)(frame.f_20, entry);
  gen_callee_0026623c(value + 0x14, frame.f_20);
  gen_callee_00265d68(frame.f_20);
  return;
}
