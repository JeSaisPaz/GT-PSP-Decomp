/* GT PSP EBOOT 0x000d0014 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_rem_arg0_adc0f6 *r2_rem_000d0014_op(GenObj_rem_arg0_adc0f6 *object, GenObj_rem_arg1_9623f5 *object2, s32 value3)
{
  GenFrame_000d0014 frame;
  s32 state;
  s32 offset;
  s32 word;
  float fvalue;
  float fvalue2;
  gen_callee_000cef9c(&frame.f_60);
  state = gen_callee3_000d75c4(GT_LOAD_P(GenObj_rem_GenObjNest_000d0014_1, object2->f_0));
  offset = gen_callee_000d5f80(GT_LOAD_P(GenObj_rem_GenObjNest_000d0014_1, object2->f_0));
  if (state == 0)
  {
    gen_callee_000cfe98(object, object2, value3, 0xffffffff);
  }
  else
  {
    fvalue2 = (float) offset;
    if (offset < 1)
    {
      offset = 1;
      fvalue2 = 1.0f;
    }
    word = value3;
    if (offset <= value3)
    {
      word = offset + (-1);
    }
    fvalue = (float) gen_callee_000f7028(state, object2, value3, 0xffffffff);
    frame.f_48 = (fvalue / fvalue2) * ((float) word);
    gen_calleefix1_000cf90c(frame.f_48, 0, GT_LOAD_P(GenObj_rem_GenObjNest_000d0014_1, object2->f_0)->f_61c, &frame.f_60, &frame.f_54, 6);
    object->f_0 = GenBitsF32((u32) frame.f_60);
    object->f_4 = GenBitsF32((u32) frame.f_5c);
    object->f_8 = GenBitsF32((u32) frame.f_58);
    object->f_c = GenBitsF32((u32) frame.f_54);
    object->f_14 = GenBitsF32((u32) frame.f_4c);
    object->f_10 = GenBitsF32((u32) frame.f_50);
    object->f_20 = 1;
    object->f_18 = frame.f_48;
    object->f_1c = frame.f_44;
  }
  return object;
}
