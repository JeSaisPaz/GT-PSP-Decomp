/* GT PSP EBOOT 0x0036d394 - leaf helper */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_0036d394(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0036d394 frame;
  s64 offset;
  s64 word;
  u64 state;
  u32 state2;
  u32 state3;
  u32 *handle;
  u32 offset2;
  u32 state4;
  u32 word2;
  u32 offset3;
  handle = &frame.f_48;
  frame.f_70 = value;
  frame.f_6c = value2;
  frame.f_68 = value3;
  frame.f_64 = value4;
  gen_callee2_0036e314(&frame.f_70, &frame.f_60);
  gen_callee2_0036e314(&frame.f_68, handle);
  if (frame.f_60 < 2)
  {
    label_1:
    frame.f_5c = (u32) (frame.f_5c != frame.f_44);

    return gen_callee_0036e030(&frame.f_60);
  }
  if (1 < frame.f_48)
  {
    if (frame.f_60 == 4)
    {
      if (frame.f_48 != 2)
        goto label_1;
      label_2:
      handle = gen_arru32_004926b0;

      goto label_3;
    }
    if (frame.f_48 == 4)
    {
      if (frame.f_60 == 2)
        goto label_2;
    }
    else
    {
      if (frame.f_60 == 2)
        goto label_1;
      if (frame.f_48 != 2)
      {
        offset = ((u64) frame.f_50) * ((u64) frame.f_34);
        state2 = (u32) (((u64) offset) >> 0x20);
        word = (((u64) frame.f_38) * ((u64) frame.f_4c)) + offset;
        offset3 = (u32) word;
        state4 = (u32) (((u64) word) >> 0x20);
        state3 = (u32) (((u64) frame.f_38) * ((u64) frame.f_50));
        offset2 = (u32) ((((u64) frame.f_38) * ((u64) frame.f_50)) >> 0x20);
        if ((state4 < state2) || ((state4 == state2) && (offset3 < ((u32) offset))))
        {
          word2 = 1;
        }
        else
        {
          word2 = 0;
        }
        offset3 = offset2 + offset3;
        frame.f_20 = ((((u64) frame.f_34) * ((u64) frame.f_4c)) + ((((u64) word2) << 32) | ((u32) state4))) + ((u64) (offset3 < offset2));
        frame.f_28 = (frame.f_58 + frame.f_40) + 4;
        frame.f_2c = (u32) (frame.f_5c != frame.f_44);
        if (0x1fffffffffffffff < frame.f_20)
        {
          state2 = ((s32) (frame.f_20 >> 0x20)) * (-0x80000000);
          state = frame.f_20;
          do
          {
            offset2 = (u32) (state >> 0x21);
            frame.f_20 = (((u64) offset2) << 32) | ((u32) (state2 | (((u32) state) >> 1)));
            frame.f_28 = frame.f_28 + 1;
            if ((state & 1) != 0)
            {
              state3 = (offset3 << 0x1f) | (state3 >> 1);
              offset3 = (offset3 >> 1) | 0x80000000;
            }
            state2 = offset2 << 0x1f;
            state = frame.f_20;
          }
          while (0x1fffffff < offset2);
        }
        if (frame.f_20 < 0x1000000000000000)
        {
          state2 = offset3;
          do
          {
            state = frame.f_20 << 1;
            offset3 = (state3 >> 0x1f) | (state2 << 1);
            state3 = state3 << 1;
            frame.f_28 = frame.f_28 + (-1);
            offset2 = (u32) state;
            if (((s32) state2) < 0)
            {
              offset2 = ((u32) state) | 1;
            }
            frame.f_20 = (((u64) ((s32) (state >> 0x20))) << 32) | ((u32) offset2);
            state2 = offset3;
          }
          while (state < 0x1000000000000000);
        }
        if ((((((u32) frame.f_20) & 0xff) == 0x80) && ((frame.f_20 & 0x100) == 0)) && ((state3 != 0) || (offset3 != 0)))
        {
          frame.f_20 = (frame.f_20 + 0x80) & 0xffffffffffffff00;
        }
        frame.f_30 = 3;
        return gen_callee_0036e030(&frame.f_30);
      }
    }
  }
  frame.f_44 = (u32) (frame.f_5c != frame.f_44);
  label_3:
  return gen_callee_0036e030(handle);
}
