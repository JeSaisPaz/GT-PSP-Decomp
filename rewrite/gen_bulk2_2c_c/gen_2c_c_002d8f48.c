/* GT PSP EBOOT 0x002d8f48 - leaf helper */
#include "gen_bulk2_2c_c.h"

u32 gen_2c_c_002d8f48(GenObj_2c_c_arg0_ed3682 *value, u32 value2, u32 value3, s32 value4, u32 value5)
{
  s64 word;
  u32 word2;
  u32 state;
  s32 offset;
  u32 offset2;
  u32 offset3;
  s32 result;
  s32 state2;
  (void) value2;
  state = value->f_20;
  offset3 = value->f_24;
  offset2 = value->f_28;
  if ((value5 & 0x10) != 0)
  {
    offset3 = 0;
    offset2 = state;
  }
  word2 = ~(offset2 | offset3);
  if ((value5 & 0x20) != 0)
  {
    offset3 = 0xffffffff;
    offset2 = 0xffffffff;
    word2 = 0;
  }
  if (((-1) < ((s32) word2)) || (((s32) offset2) <= ((s32) offset3)))
  {
    if ((((s32) state) >> 0x1f) < value4)
    {
      return state;
    }
    if (value4 != (((s32) state) >> 0x1f))
    {
      return value3;
    }
    if (state < value3)
    {
      return state;
    }
    return value3;
  }
  offset = (s32) value->f_a;
  result = offset2 - offset3;
  if (value4 < (((s32) offset2) >> 0x1f))
  {
    return value3;
  }
  if (((((s32) offset2) >> 0x1f) == value4) && (value3 < offset2))
  {
    return value3;
  }
  if (offset == 0)
  {
    label_1:
    offset = gen_callee_0036bba4(value3 - offset3, (value4 - (((s32) offset3) >> 0x1f)) - ((u32) (value3 < offset3)), result, result >> 0x1f);

    offset3 = offset3 + offset;
  }
  else
  {
    if (0 < offset)
    {
      word = (((s64) result) * ((s64) offset)) + ((s64) ((s32) offset2));
      state2 = (s32) (((u64) word) >> 0x20);
      if ((value4 < state2) || ((state2 == value4) && (value3 < ((u32) word))))
        goto label_1;
    }
    offset3 = offset2 + (value3 - (result * (offset + 1)));
  }
  return offset3;
}
