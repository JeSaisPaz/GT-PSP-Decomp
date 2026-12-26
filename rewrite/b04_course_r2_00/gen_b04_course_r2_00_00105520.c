/* GT PSP EBOOT 0x00105520 - leaf helper */
#include "b04_course_r2_00.h"
u64 gen_b04_course_r2_00_00105520(Arg0Object_bf0bda *value, u32 value2)
{
  Frame_00105520 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s32 state;
  s32 offset;
  float value_f;
  u8 word;
  s32 delta;
  float scale_f;
  state = FUN_00105468(value, value2);
  word = 1;
  if ((state == 0) && ((word = 0, 0 < value->s32_10)))
  {
    delta = 0;
    scale_f = 3.4028235e+38f;
    offset = value->s32_14;
    while (1)
    {
      offset = offset + (delta * 0x40);
      value_f = gt_fpu_from_bits((s32) (FUN_00104f70(offset, value2) >> 32));
      delta = delta + 1;
      if (value_f < scale_f)
      {
        state = offset;
        scale_f = value_f;
      }
      if (value->s32_10 <= delta)
        break;
      offset = value->s32_14;
    }

    word = 0;
  }
  frame.slot_5c = (((u32) (((u32) ((((u32) frame.slot_5c) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) word) & 255);
  return (((u64) frame.slot_5c) << 32) | ((u32) state);
}
