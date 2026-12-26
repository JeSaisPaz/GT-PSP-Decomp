/* GT PSP EBOOT 0x002830c8 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 fn_str_hfunctionvalue_002830c8(GenObj_26_d_arg0_8c40ca *value)
{
  GenFrame_002830c8 frame;
  GenObj_26_d_002830c8_ptr *entry;
  gen_callee_00272aa0(frame.f_20);
  entry = GT_LOAD_P(GenObj_26_d_002830c8_ptr, value->f_14);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad90c);
  }
  GT_LOAD_FN(GenVfn_002830c8_1, GT_LOAD_P(GenVt_002830c8_ptr, entry->f_0)->f_38)(entry, frame.f_20, 0, 0);
  return gen_callee_002579ec(frame.f_20);
}
