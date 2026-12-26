/* GT PSP EBOOT 0x0027f8c0 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_0027f8c0(GenObj_26_c_arg0_4fe34e *value, u8 *object2, u32 value3, GenObj_26_c_arg3_132863 *object4)
{
  GenFrame_0027f8c0 frame;
  s64 state;
  GenObj_26_c_0027f8c0_ptr *entry;
  s64 state2;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_c_0027f8c0_ptr, object4->f_0);
  state = value->f_18;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad68c);
  }
  state2 = GT_LOAD_FN(GenVfn_0027f8c0_1, GT_LOAD_P(GenVt_0027f8c0_ptr, entry->f_0)->f_40)(entry);
  gen_callee_00293a6c(frame.f_30, state2 != state);
  if (((void *) object2) != frame.f_30)
  {
    gen_callee_00257ad8(object2, frame.f_30[0]);
  }
  return gen_callee2_002579ec(frame.f_30);
}
