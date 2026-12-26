/* GT PSP EBOOT 0x002931b4 - leaf helper */
#include "gen_bulk2_26_e.h"

u32 gen_26_e_002931b4(GenObj_26_e_arg0_baac01 *object, s32 *object2, u32 value3, u32 value4, u32 value5)
{
  GenFrame_002931b4 frame;
  s32 state;
  gen_callee_00272aa0(frame.f_30);
  GT_LOAD_FN(GenVfn_002931b4_1, GT_LOAD_P(GenVt_002931b4_object, object->f_0)->f_38)(object, frame.f_30, value3, value4, value5);
  state = *object2;
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_004ae268);
  }
  gen_callee_0025d584(state, frame.f_30);
  return gen_callee_002579ec(frame.f_30);
}
