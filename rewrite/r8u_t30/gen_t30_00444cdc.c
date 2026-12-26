/* GT PSP EBOOT 0x00444cdc - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_00444cdc(GenObj_t30_arg0_7137c6 *value, GenObj_t30_arg1_9f2456 *object2, GenObj_t30_arg2_bd4cc2 *value3)
{
  GenFrame_00444cdc frame;
  s16 state;
  s32 result;
  s32 result2;
  s32 state2;
  s32 offset;
  offset = object2->f_8;
  frame.f_24 = object2->f_c;
  frame.f_30 = object2->f_0;
  GT_STORE_P(frame.f_2c , GT_LOAD_P(GenObj_t30_GenObjNest_00444cdc_1, object2->f_4));
  state2 = value3->f_8;
  if (offset != state2)
  {
    frame.f_28 = offset;
    if (value->f_c != 0)
    {
      result = -1;
      if (offset != 0)
      {
        result = (s32) ((s16) (((s16) ((offset - GT_LOAD_P(GenObj_t30_GenObjNest_00444cdc_1, value->f_4)->f_0) >> 4)) * (-0x1111)));
      }
      gen_callee_00442dac(value->f_c, result, value);
    }
    frame.f_24 = frame.f_28;
    state = gen_callee_00442d74(frame.f_28, &frame.f_30, offset);
    frame.f_28 = 0;
    if ((-1) < state)
    {
      frame.f_28 = GT_LOAD_P(GenObj_t30_GenObjNest_00444cdc_1, frame.f_2c)->f_0 + (state * 0xf0);
    }
    if (frame.f_28 != state2)
    {
      result = offset;
      while (1)
      {
        offset = frame.f_28;
        result2 = -1;
        if (frame.f_28 != 0)
        {
          result2 = (s32) ((s16) (((s16) ((frame.f_28 - GT_LOAD_P(GenObj_t30_GenObjNest_00444cdc_1, value->f_4)->f_0) >> 4)) * (-0x1111)));
        }
        gen_callee2_00442dac(result, result2, value, frame.f_28);
        frame.f_24 = frame.f_28;
        state = gen_callee_00442d74(frame.f_28, &frame.f_30, offset);
        frame.f_28 = 0;
        if ((-1) < state)
        {
          frame.f_28 = GT_LOAD_P(GenObj_t30_GenObjNest_00444cdc_1, frame.f_2c)->f_0 + (state * 0xf0);
        }
        if (frame.f_28 == state2)
          break;
        result = offset;
      }

    }
    state2 = -1;
    if (value->f_8 != 0)
    {
      state2 = (s32) ((s16) (((s16) ((value->f_8 - GT_LOAD_P(GenObj_t30_GenObjNest_00444cdc_1, value->f_4)->f_0) >> 4)) * (-0x1111)));
    }
    gen_callee2_00442dac(offset, state2, value, offset);
  }
  return;
}
