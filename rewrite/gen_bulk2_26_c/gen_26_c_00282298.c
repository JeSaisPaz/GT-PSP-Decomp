/* GT PSP EBOOT 0x00282298 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_00282298(GenObj_26_c_arg0_5c4f79 *value, u8 *object2, u32 value3, GenObj_26_c_arg3_a528d6 *object4)
{
  GenFrame_00282298 frame;
  s32 state;
  GenObj_26_c_00282298_ptr *entry;
  s32 state2;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_c_00282298_ptr, object4->f_0);
  state2 = value->f_14;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad81c);
  }
  state = GT_LOAD_FN(GenVfn_00282298_1, GT_LOAD_P(GenVt_00282298_ptr, entry->f_0)->f_3c)(entry);
  gen_callee_00281b1c(frame.f_20, state <= state2);
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee2_002579ec(frame.f_20);
}
