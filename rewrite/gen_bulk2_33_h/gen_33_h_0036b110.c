/* GT PSP EBOOT 0x0036b110 - leaf helper */
#include "gen_bulk2_33_h.h"

s32 gen_33_h_0036b110(u32 value, u32 value2)
{
  u32 result;
  u32 result2;
  s32 offset;
  u64 result3;
  result2 = gen_data_004b2914;
  result = gen_data_004b2910;
  offset = gen_callee_0036db30(value, value2, gen_data_004b2910, gen_data_004b2914);
  if (offset < 0)
  {
    offset = gen_callee2_0036ddc8(value, value2, result, result2);
    return offset;
  }
  result3 = gen_callee2_0036d2b0(value, value2, result, result2);
  offset = gen_callee3_0036ddc8((s32) result3, (s32) (((u64) result3) >> 0x20));
  return offset + (-0x80000000);
}
