/* GT PSP EBOOT 0x002c2fe0 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002c2fe0(R5uObj_002c2fe0_value *value, u32 value2, u32 value3)
{
  R5uFrame_002c2fe0 frame;
  s32 state;
  s32 *handle;
  u32 word;
  r5u_callee3_003304e0(gt_u32_from_ptr(value));
  value->f_28 = 1;
  state = sceAtracSetDataAndGetID(value2, value3);
  word = 0;
  if ((-1) < state)
  {
    value->f_2c = state;
    state = sceAtracIsSecondBufferNeeded(state);
    word = 0;
    if (state == 0)
    {
      state = sceAtracGetRemainFrame(value->f_2c_u32, &frame.f_2c);
      if (state == 0)
      {
        frame.f_30 = 0;
        handle = &frame.f_30;
        if ((-1) < frame.f_2c)
        {
          handle = &frame.f_2c;
        }
        state = *handle;
        value->f_30 = 2;
        value->f_38 = state / 2;
        state = sceAtracGetMaxSample(value->f_2c_u32, &frame.f_28);
        if ((-1) < state)
        {
          value->f_34 = frame.f_28;
          frame.f_24 = 0;
          frame.f_20 = 0;
          frame.f_1c[0] = 0;
          state = sceAtracGetSoundSample(value->f_2c_u32, &frame.f_24, &frame.f_20, frame.f_1c);
          if ((-1) < state)
          {
            if (((((-1) < frame.f_20) && (frame.f_20 <= frame.f_24)) && ((-1) < frame.f_1c[0])) && (frame.f_1c[0] <= frame.f_24))
            {
              sceAtracSetLoopNum(value->f_2c_u32, 0xffffffff);
            }
            word = 1;
            value->f_3c = frame.f_24;
            value->f_40 = frame.f_20;
            value->f_44 = frame.f_1c[0];
            value->f_28 = 0;
            goto label_1;
          }
        }
      }
      word = 0;
    }
  }
  label_1:
  r5u_callee3_0033057c(value);

  return word;
}
