/* GT PSP EBOOT 0x00444ec4 - leaf helper */
#include "r8u_t21.h"

void r8u_t21_00444ec4(GenObj_t21_arg0_a6fb9b *value, GenObj_t21_arg1_b293d0 *object2, GenObj_t21_arg2_9ca195 *value3)
{
  GenFrame_00444ec4 frame;
  s32 offset;
  s32 result;
  s32 state;
  frame.f_14 = object2->f_c;
  frame.f_20 = object2->f_0;
  frame.f_1c = object2->f_4;
  frame.f_18 = object2->f_8;
  state = value3->f_c;
  if (state == 0)
  {
    gen_callee_00444cdc(value, &frame.f_20, value3);
  }
  else
    if (value3->f_8 != frame.f_18)
  {
    if (value->f_c == 0)
    {
      offset = value->f_8;
    }
    else
    {
      state = -1;
      if (frame.f_18 != 0)
      {
        state = (s32) ((s16) (((s16) ((frame.f_18 - GT_LOAD_P(GenObj_t21_GenObjNest_00444ec4_1, value->f_4)->f_0) >> 4)) * (-0x1111)));
      }
      gen_callee_00442dac(value->f_c, state, value);
      state = value3->f_c;
      offset = value->f_8;
    }
    result = -1;
    if (offset != 0)
    {
      result = (s32) ((s16) (((s16) ((offset - GT_LOAD_P(GenObj_t21_GenObjNest_00444ec4_1, value->f_4)->f_0) >> 4)) * (-0x1111)));
    }
    gen_callee3_00442dac(state, result, value, value);
    return;
  }
  return;
}
