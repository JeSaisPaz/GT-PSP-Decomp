/* GT PSP EBOOT 0x002928c4 - leaf helper */
#include "gen_bulk2_26_e.h"

u32 gen_26_e_002928c4(GenObj_26_e_arg0_b39130 *value, u8 *object2, u32 value3, GenObj_26_e_arg3_d5f2e0 *object4)
{
  GenFrame_002928c4 frame;
  s8 state;
  s32 state2;
  GenObj_26_e_002928c4_ptr *entry;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_e_002928c4_ptr, object4->f_0);
  state = value->f_14;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae1e8);
  }
  state2 = GT_LOAD_FN(GenVfn_002928c4_1, GT_LOAD_P(GenVt_002928c4_ptr, entry->f_0)->f_34)(entry);
  gen_callee_00293a6c(frame.f_20, state < state2);
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee_002579ec(frame.f_20);
}
