/* GT PSP EBOOT 0x0036d720 - leaf helper */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_0036d720(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_0036d720 frame;
  u8 word;
  u32 state;
  u32 word2;
  u32 *handle;
  u32 word3;
  u32 offset;
  u32 offset2;
  u32 word4;
  s32 offset3;
  u32 word5;
  u32 word6;
  frame.f_50 = value;
  frame.f_4c = value2;
  frame.f_48 = value3;
  frame.f_44 = value4;
  gen_callee2_0036e314(&frame.f_50, &frame.f_40);
  gen_callee2_0036e314(&frame.f_48, &frame.f_28);
  handle = &frame.f_40;
  if ((frame.f_40 < 2) || ((handle = &frame.f_28, frame.f_28 < 2)))
    goto label_1;
  frame.f_3c = frame.f_3c ^ frame.f_24;
  if ((frame.f_40 == 4) || (frame.f_40 == 2))
  {
    handle = &frame.f_40;
    if (frame.f_28 == frame.f_40)
    {
      return gen_callee_0036e030(gen_arru32_004926b0);
    }
    goto label_1;
  }
  if (frame.f_28 == 4)
  {
    frame.f_30 = 0;
    frame.f_2c = 0;
    frame.f_38 = 0;
    return gen_callee_0036e030(&frame.f_40);
  }
  if (frame.f_28 == 2)
  {
    frame.f_40 = 4;
    handle = &frame.f_40;
    goto label_1;
  }
  frame.f_38 = frame.f_38 - frame.f_20;
  if (frame.f_2c < frame.f_14)
  {
    label_2:
    frame.f_2c = (frame.f_30 >> 0x1f) | (frame.f_2c << 1);

    frame.f_30 = frame.f_30 << 1;
    frame.f_38 = frame.f_38 + (-1);
    word = frame.f_2c < frame.f_14;
  }
  else
  {
    word = 0;
    if ((frame.f_2c == frame.f_14) && (frame.f_30 < frame.f_18))
      goto label_2;
  }
  word2 = 0;
  word4 = 0x10000000;
  offset3 = 0x3d;
  word5 = 0;
  word6 = 0;
  while (1)
  {
    offset3 = offset3 + (-1);
    state = frame.f_30;
    word3 = frame.f_2c;
    offset = word5;
    offset2 = word6;
    if (!word)
    {
      state = frame.f_30 - frame.f_18;
      word3 = (frame.f_2c - frame.f_14) - ((u32) (frame.f_30 < state));
      offset = word5 | word2;
      offset2 = word6 | word4;
      if ((frame.f_2c == frame.f_14) && (frame.f_30 < frame.f_18))
      {
        state = frame.f_30;
        word3 = frame.f_2c;
        offset = word5;
        offset2 = word6;
      }
    }
    word2 = (word4 << 0x1f) | (word2 >> 1);
    word4 = word4 >> 1;
    frame.f_2c = (state >> 0x1f) | (word3 << 1);
    frame.f_30 = state << 1;
    if (offset3 == 0)
      break;
    word = frame.f_2c < frame.f_14;
    word5 = offset;
    word6 = offset2;
  }

  if ((offset & 0xff) == 0x80)
  {
    if ((offset & 0x100) == 0)
    {
      if ((frame.f_30 != 0) || (frame.f_2c != 0))
      {
        offset2 = ((offset + 0x80) < offset) + offset2;
        offset = (offset + 0x80) & 0xffffff00;
        goto label_3;
      }
      frame.f_30 = offset;
    }
    else
    {
      frame.f_30 = offset;
    }
  }
  else
  {
    label_3:
    frame.f_30 = offset;

  }
  handle = &frame.f_40;
  frame.f_2c = offset2;
  label_1:
  return gen_callee_0036e030(handle);
}
