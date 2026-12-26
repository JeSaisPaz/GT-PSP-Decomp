/* GT PSP EBOOT 0x002662a0 - leaf helper */
#include "gen_bulk2_26_misc.h"

void gen_26_misc_002662a0(s32 value, GenObj_26_misc_arg1_ad06d8 *object2)
{
  GenFrame_002662a0 frame;
  GenObj_26_misc_002662a0_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_misc_002662a0_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ac44c);
  }
  GT_LOAD_FN(GenVfn_002662a0_1, GT_LOAD_P(GenVt_002662a0_ptr, entry->f_0)->f_5c)(frame.f_20, entry);
  gen_callee_0026623c(value + 0x14, frame.f_20);
  gen_callee_00265d68(frame.f_20);
  return;
}
