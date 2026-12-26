/* GT PSP EBOOT 0x0036af68 - leaf helper */
#include "gen_bulk2_33_h.h"

float gen_33_h_0036af68(u32 value, s32 value2)
{
  u32 result;
  u32 result2;
  u32 result3;
  u32 result4;
  u32 state;
  u64 result5;
  u64 result6;
  state = (((u32) ((value - 1) < value)) + value2) + 0x1fffff;
  if (((state < 0x400000) && ((state != 0x3fffff) || ((value - 1) != 0xffffffff))) || ((value & 0x7ff) == 0))
  {
    result5 = gen_callee_0036dce0(value2);
    result4 = gen_data_004b290c;
    result3 = gen_data_004b2908;
    result5 = gen_callee_0036d394((s32) result5, (s32) (((u64) result5) >> 0x20), gen_data_004b2908, gen_data_004b290c);
    result6 = gen_callee_0036dce0(value);
  }
  else
  {
    value = (value & 0xfffff800) | 0x800;
    result5 = gen_callee_0036dce0(value2);
    result4 = gen_data_004b290c;
    result3 = gen_data_004b2908;
    result5 = gen_callee_0036d394((s32) result5, (s32) (((u64) result5) >> 0x20), gen_data_004b2908, gen_data_004b290c);
    result6 = gen_callee_0036dce0(value);
  }
  result2 = (u32) (((u64) result6) >> 0x20);
  result = (u32) (((u64) result5) >> 0x20);
  if (((s32) value) < 0)
  {
    result6 = gen_callee_0036d328((s32) result6, result2, result3, result4);
    result5 = gen_callee_0036d328((s32) result5, result, (s32) result6, (s32) (((u64) result6) >> 0x20));
    return gen_callee2_0036dec8((s32) result5, (s32) (((u64) result5) >> 0x20));
  }
  result5 = gen_callee_0036d328((s32) result5, result, (s32) result6, result2);
  return gen_callee2_0036dec8((s32) result5, (s32) (((u64) result5) >> 0x20));
}
