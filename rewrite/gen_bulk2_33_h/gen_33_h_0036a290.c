/* GT PSP EBOOT 0x0036a290 - leaf helper */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_0036a290(u32 value, u32 value2)
{
  s32 state;
  u32 offset;
  u32 state2;
  u32 offset2;
  u32 word;
  u64 result;
  offset2 = (value2 & 0x7fffffff) >> 0x14;
  offset = offset2 - 0x3ff;
  state2 = value;
  word = value2;
  if (((s32) offset) < 0x14)
  {
    if (((s32) offset) < 0)
    {
      result = gen_callee_0036d328(value, value2, gen_data_004b28d8, gen_data_004b28dc);
      state = gen_callee_0036da90((s32) result, (s32) (((u64) result) >> 0x20), 0, 0);
      if (0 < state)
      {
        state2 = 0;
        word = 0;
        if ((((s32) value2) < 0) && ((word = 0xbff00000, (value == 0) && ((value2 & 0x7fffffff) == 0))))
        {
          state2 = value;
          word = value2;
        }
      }
    }
    else
    {
      offset2 = 0xfffff >> (offset & 0x1f);
      if (((offset2 & value2) != 0) || (value != 0))
      {
        result = gen_callee_0036d328(value, value2, gen_data_004b28d8, gen_data_004b28dc);
        state = gen_callee_0036da90((s32) result, (s32) (((u64) result) >> 0x20), 0, 0);
        if (0 < state)
        {
          if (((s32) value2) < 0)
          {
            state2 = 0;
            word = (value2 + (0x100000 >> (offset & 0x1f))) & (~offset2);
          }
          else
          {
            state2 = 0;
            word = value2 & (~offset2);
          }
        }
      }
    }
  }
  else
    if (((s32) offset) < 0x34)
  {
    offset2 = 0xffffffff >> ((offset2 - 0x413) & 0x1f);
    if ((offset2 & value) != 0)
    {
      result = gen_callee_0036d328(value, value2, gen_data_004b28d8, gen_data_004b28dc);
      state = gen_callee_0036da90((s32) result, (s32) (((u64) result) >> 0x20), 0, 0);
      if (0 < state)
      {
        if (((s32) value2) < 0)
        {
          if (offset == 0x14)
          {
            word = value2 + 1;
            state2 = value & (~offset2);
          }
          else
          {
            state2 = value + (1 << ((0x34 - offset) & 0x1f));
            word = value2 + (state2 < value);
            state2 = state2 & (~offset2);
          }
        }
        else
        {
          state2 = value & (~offset2);
        }
      }
    }
  }
  else
    if (offset == 0x400)
  {
    result = gen_callee3_0036d328(value, value2, value, value2);
    return result;
  }
  return (((u64) word) << 32) | ((u32) state2);
}
