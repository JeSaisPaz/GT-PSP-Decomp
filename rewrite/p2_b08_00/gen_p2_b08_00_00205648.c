/* GT PSP EBOOT 0x00205648 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_00205648(Arg0Object_fccf30 *value, s32 value2)
{
  Frame_00205648 frame;
  u8 word;
  s32 offset;
  s32 delta;
  s32 distance;
  s32 stride;
  s32 state;
  s32 amount;
  s32 status;
  amount = 0;
  frame.slot_40 = ((value->s32_ec - value->s32_e8) >> 2) + 1;
  status = ((value->s32_f8 - value->s32_f4) >> 2) + 1;
  FUN_0040e584(&value->s32_e8, value->s32_e8 + (value2 * 4));
  frame.slot_5c = 0;
  state = ((value->s32_ec - value->s32_e8) >> 2) + 1;
  frame.slot_58 = 0;
  frame.slot_54 = 0;
  delta = (status * state) * 0x10;
  offset = fn_str_pdi_ablock_2dd3_00331840(0x10, delta);
  frame.slot_54 = offset + delta;
  frame.slot_5c = offset;
  frame.slot_58 = offset;
  FUN_001f609c(frame.slot_50);
  FUN_0040e51c(offset, status * state, frame.slot_50, frame.slot_5f);
  FUN_001f5b74(frame.slot_50);
  frame.slot_58 = delta + frame.slot_5c;
  if (0 < status)
  {
    do
    {
      if (0 < state)
      {
        delta = 0;
        distance = 0;
        offset = amount * frame.slot_40;
        stride = (amount * state) * 0x10;
        do
        {
          FUN_fb5b_001f7570(stride + frame.slot_5c, value->s32_100 + ((delta + offset) * 0x10));
          word = distance == value2;
          distance = distance + 1;
          delta = (delta + ((u32) word)) + 1;
          stride = stride + 0x10;
        }
        while (state != distance);
      }
      amount = amount + 1;
    }
    while (status != amount);
  }
  if ((&value->s32_100) != (&frame.slot_5c))
  {
    FUN_0040ee58(((void *) value) + 0x100, (void *) &frame.slot_5c);
  }
  FUN_0040e060(frame.slot_5c, frame.slot_58, &frame.slot_60);
  if (frame.slot_5c != 0)
  {
    FUN_00331254(frame.slot_5c);
  }
  return;
}
