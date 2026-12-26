/* GT PSP EBOOT 0x0036a52c - leaf helper */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_0036a52c(u32 value, u32 value2)
{
  s32 word;
  u32 offset;
  u32 word2;
  u32 state;
  u32 result;
  u32 result2;
  u64 result3;
  offset = (value2 & 0x7fffffff) >> 0x14;
  state = offset - 0x3ff;
  word = ((s32) value2) >> 0x1f;
  if (((s32) state) < 0x14)
  {
    if (((s32) state) < 0)
    {
      if ((value == 0) && ((value2 & 0x7fffffff) == 0))
      {
        return (((u64) value2) << 32) | ((u32) value);
      }
      offset = value | (value2 & 0xfffff);
      result = *((u32 *) (((void *) gen_arru32_004926a0) + (word * (-8))));
      result2 = *((u32 *) (((void *) gen_arru32_004926a4) + (word * (-8))));
      result3 = gen_callee_0036d328(result, result2, value, (((offset | (-offset)) >> 0xc) & 0x80000) | (value2 & 0xfffe0000));
      result3 = gen_callee_0036d2b0((s32) result3, (s32) (((u64) result3) >> 0x20), result, result2);
      return (((u64) ((((u32) (((u64) result3) >> 0x20)) & 0x7fffffff) | (word * (-0x80000000)))) << 32) | ((u32) ((s32) result3));
    }
    offset = 0xfffff >> (state & 0x1f);
    if ((value == 0) && ((offset & value2) == 0))
    {
      return (((u64) value2) << 32) | ((u32) value);
    }
    offset = offset >> 1;
    if ((value != 0) || ((value2 & offset) != 0))
    {
      if (state == 0x13)
      {
        value = 0x40000000;
      }
      else
      {
        value2 = (value2 & (~offset)) | (0x20000 >> (state & 0x1f));
      }
    }
  }
  else
  {
    if (0x33 < ((s32) state))
    {
      if (state == 0x400)
      {
        result3 = gen_callee3_0036d328(value, value2, value, value2);
        return result3;
      }
      return (((u64) value2) << 32) | ((u32) value);
    }
    offset = offset - 0x413;
    state = 0xffffffff >> (offset & 0x1f);
    word2 = state >> 1;
    if ((value & state) == 0)
    {
      return (((u64) value2) << 32) | ((u32) value);
    }
    if ((value & word2) != 0)
    {
      value = (value & (~word2)) | (0x40000000 >> (offset & 0x1f));
    }
  }
  result = *((u32 *) (((void *) gen_arru32_004926a0) + (word * (-8))));
  result2 = *((u32 *) (((void *) gen_arru32_004926a4) + (word * (-8))));
  result3 = gen_callee_0036d328(result, result2, value, value2);
  result3 = gen_callee_0036d2b0((s32) result3, (s32) (((u64) result3) >> 0x20), result, result2);
  return result3;
}
