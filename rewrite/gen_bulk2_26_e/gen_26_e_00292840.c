/* GT PSP EBOOT 0x00292840 - leaf helper */
#include "gen_bulk2_26_e.h"

u32 gen_26_e_00292840(GenObj_26_e_arg0_b39130 *value, u8 *object2, u32 value3, GenObj_26_e_arg3_da948b *object4)
{
  GenFrame_00292840 frame;
  s8 state;
  s32 state2;
  GenObj_26_e_00292840_ptr *entry;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_e_00292840_ptr, object4->f_0);
  state = value->f_14;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae1e8);
  }
  state2 = GT_LOAD_FN(GenVfn_00292840_1, GT_LOAD_P(GenVt_00292840_ptr, entry->f_0)->f_34)(entry);
  gen_callee_00293a6c(frame.f_20, state2 <= state);
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee_002579ec(frame.f_20);
}
