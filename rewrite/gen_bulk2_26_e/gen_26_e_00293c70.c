/* GT PSP EBOOT 0x00293c70 - leaf helper */
#include "gen_bulk2_26_e.h"

u32 gen_26_e_00293c70(GenObj_26_e_arg0_b39130 *value, u8 *object2, u32 value3, GenObj_26_e_arg3_260fc2 *object4)
{
  GenFrame_00293c70 frame;
  s8 state;
  u32 state2;
  GenObj_26_e_00293c70_ptr *entry;
  (void) value3;
  state = value->f_14;
  entry = GT_LOAD_P(GenObj_26_e_00293c70_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae298);
  }
  state2 = GT_LOAD_FN(GenVfn_00293c70_1, GT_LOAD_P(GenVt_00293c70_ptr, entry->f_0)->f_30)(entry);
  gen_callee_00293a6c(frame.f_20, (state != '\0') == state2);
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee_002579ec(frame.f_20);
}
