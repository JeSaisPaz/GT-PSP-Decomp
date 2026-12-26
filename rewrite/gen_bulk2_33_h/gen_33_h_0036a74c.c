/* GT PSP EBOOT 0x0036a74c - leaf helper */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_0036a74c(s32 value, u32 value2, s32 value3)
{
  s32 offset;
  u32 offset2;
  u32 result;
  u32 result2;
  u32 result3;
  u32 result4;
  u64 result5;
  result5 = (((u64) value2) << 32) | ((u32) value);
  offset2 = (value2 & 0x7fffffff) >> 0x14;
  if (offset2 == 0)
  {
    if ((value == 0) && ((value2 & 0x7fffffff) == 0))
    {
      return result5;
    }
    result5 = gen_callee_0036d394(value, value2, gen_data_004b28e0, gen_data_004b28e4);
    result2 = (u32) (((u64) result5) >> 0x20);
    offset2 = ((result2 & 0x7fffffff) >> 0x14) - 0x36;
    if (value3 < (-50000))
    {
      result5 = gen_callee_0036d394((s32) result5, result2, gen_data_004b28e8, gen_data_004b28ec);
      return result5;
    }
  }
  result2 = (u32) (((u64) result5) >> 0x20);
  result = (u32) result5;
  offset = offset2 + value3;
  if (offset2 == 0x7ff)
  {
    result5 = gen_callee_0036d328(result, result2, result, result2);
    return result5;
  }
  if (offset < 0x7ff)
  {
    if (0 < offset)
    {
      return (((u64) ((result2 & 0x800fffff) | (offset * 0x100000))) << 32) | ((u32) result);
    }
    if ((-0x36) < offset)
    {
      result5 = gen_callee_0036d394(result, (result2 & 0x800fffff) | ((offset + 0x36) * 0x100000), gen_data_004b28f8, gen_data_004b28fc);
      return result5;
    }
    if (value3 < 0xc351)
    {
      result3 = gen_data_004b28e8;
      result4 = gen_data_004b28ec;
      goto label_1;
    }
  }
  result3 = gen_data_004b28f0;
  result4 = gen_data_004b28f4;
  label_1:
  result5 = gen_callee_0036ae10(result3, result4, result, result2);

  result5 = gen_callee_0036d394((s32) result5, (s32) (((u64) result5) >> 0x20), result3, result4);
  return result5;
}
