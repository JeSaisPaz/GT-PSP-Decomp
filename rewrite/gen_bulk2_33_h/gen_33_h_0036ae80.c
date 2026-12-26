/* GT PSP EBOOT 0x0036ae80 - leaf helper */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_0036ae80(s32 value, u32 value2)
{
  u32 result;
  u32 result2;
  u32 result3;
  u32 result4;
  u64 result5;
  u64 result6;
  u64 result7;
  result5 = gen_callee_0036dce0(value2);
  result2 = gen_data_004b2904;
  result = gen_data_004b2900;
  result7 = gen_callee_0036d394((s32) result5, (s32) (((u64) result5) >> 0x20), gen_data_004b2900, gen_data_004b2904);
  result3 = (u32) (((u64) result7) >> 0x20);
  result6 = gen_callee_0036dce0(value);
  result4 = (u32) (((u64) result6) >> 0x20);
  if (value < 0)
  {
    result6 = gen_callee_0036d328((s32) result6, result4, result, result2);
    return gen_callee2_0036d328((s32) result7, result3, (s32) result6, (s32) (((u64) result6) >> 0x20));
  }
  return gen_callee2_0036d328((s32) result7, result3, (s32) result6, result4);
}
