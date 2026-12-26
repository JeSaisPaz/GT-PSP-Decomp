/* GT PSP EBOOT 0x0027fb70 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_0027fb70(GenObj_26_c_arg0_9132ca *value, u8 *object2, u32 value3, GenObj_26_c_arg3_5bd212 *object4)
{
  GenFrame_0027fb70 frame;
  s32 state;
  u32 result;
  GenObj_26_c_0027fb70_ptr *entry;
  u32 state2;
  s32 state3;
  u64 result2;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_c_0027fb70_ptr, object4->f_0);
  state2 = value->f_18;
  state3 = value->f_1c;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad68c);
  }
  result2 = GT_LOAD_FN(GenVfn_0027fb70_1, GT_LOAD_P(GenVt_0027fb70_ptr, entry->f_0)->f_40)(entry);
  state = (s32) (((u64) result2) >> 0x20);
  result = 0;
  if ((state3 <= state) && ((state != state3) || (state2 <= ((u32) result2))))
  {
    result = 1;
  }
  gen_callee_00293a6c(frame.f_30, result);
  if (((void *) object2) != frame.f_30)
  {
    gen_callee_00257ad8(object2, frame.f_30[0]);
  }
  return gen_callee2_002579ec(frame.f_30);
}
