/* GT PSP EBOOT 0x00369284 - leaf helper */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_00369284(u32 value, u32 value2, u32 value3, u32 value4, s32 value5)
{
  s32 state;
  u32 result;
  u32 result2;
  u32 result3;
  u32 result4;
  u32 result5;
  u64 result6;
  u64 result7;
  result6 = (((u64) value2) << 32) | ((u32) value);
  if ((0x3e3fffff < (value2 & 0x7fffffff)) || ((state = gen_callee_0036ddc8(value, value2), state != 0)))
  {
    result6 = gen_callee_0036d394(value, value2, value, value2);
    result3 = (u32) (((u64) result6) >> 0x20);
    result = (u32) result6;
    result6 = gen_callee_0036d394(value, value2, result, result3);
    result4 = (u32) (((u64) result6) >> 0x20);
    result2 = (u32) result6;
    result6 = gen_callee_0036d394(result, result3, gen_data_004b28a0, gen_data_004b28a4);
    result6 = gen_callee_0036d2b0((s32) result6, (s32) (((u64) result6) >> 0x20), gen_data_004b28a8, gen_data_004b28ac);
    result6 = gen_callee_0036d394(result, result3, (s32) result6, (s32) (((u64) result6) >> 0x20));
    result6 = gen_callee_0036d328((s32) result6, (s32) (((u64) result6) >> 0x20), gen_data_004b28b0, gen_data_004b28b4);
    result6 = gen_callee_0036d394(result, result3, (s32) result6, (s32) (((u64) result6) >> 0x20));
    result6 = gen_callee_0036d2b0((s32) result6, (s32) (((u64) result6) >> 0x20), gen_data_004b28b8, gen_data_004b28bc);
    result6 = gen_callee_0036d394(result, result3, (s32) result6, (s32) (((u64) result6) >> 0x20));
    result6 = gen_callee_0036d328((s32) result6, (s32) (((u64) result6) >> 0x20), gen_data_004b28c0, gen_data_004b28c4);
    result5 = (u32) (((u64) result6) >> 0x20);
    if (value5 == 0)
    {
      result6 = gen_callee_0036d394(result, result3, (s32) result6, result5);
      result6 = gen_callee_0036d2b0((s32) result6, (s32) (((u64) result6) >> 0x20), gen_data_004b28c8, gen_data_004b28cc);
      result6 = gen_callee_0036d394(result2, result4, (s32) result6, (s32) (((u64) result6) >> 0x20));
      result6 = gen_callee_0036d328(value, value2, (s32) result6, (s32) (((u64) result6) >> 0x20));
      return result6;
    }
    result7 = gen_callee_0036d394(value3, value4, gen_data_004b28d0, gen_data_004b28d4);
    result6 = gen_callee_0036d394(result2, result4, (s32) result6, result5);
    result6 = gen_callee_0036d2b0((s32) result7, (s32) (((u64) result7) >> 0x20), (s32) result6, (s32) (((u64) result6) >> 0x20));
    result6 = gen_callee_0036d394(result, result3, (s32) result6, (s32) (((u64) result6) >> 0x20));
    result6 = gen_callee_0036d2b0((s32) result6, (s32) (((u64) result6) >> 0x20), value3, value4);
    result7 = gen_callee_0036d394(result2, result4, gen_data_004b28c8, gen_data_004b28cc);
    result6 = gen_callee_0036d328((s32) result6, (s32) (((u64) result6) >> 0x20), (s32) result7, (s32) (((u64) result7) >> 0x20));
    result6 = gen_callee_0036d2b0(value, value2, (s32) result6, (s32) (((u64) result6) >> 0x20));
  }
  return result6;
}
