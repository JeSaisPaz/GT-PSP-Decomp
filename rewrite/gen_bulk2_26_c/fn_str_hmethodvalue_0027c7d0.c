/* GT PSP EBOOT 0x0027c7d0 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 fn_str_hmethodvalue_0027c7d0(GenObj_26_c_arg0_335212 *value)
{
  GenFrame_0027c7d0 frame;
  GenObj_26_c_0027c7d0_ptr *entry;
  gen_callee2_00272aa0(frame.f_20);
  entry = GT_LOAD_P(GenObj_26_c_0027c7d0_ptr, value->f_18);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad524);
  }
  GT_LOAD_FN(GenVfn_0027c7d0_1, GT_LOAD_P(GenVt_0027c7d0_ptr, entry->f_0)->f_38)(entry, frame.f_20, ((void *) value) + 0x14, 0, 0);
  return gen_callee2_002579ec(frame.f_20);
}
