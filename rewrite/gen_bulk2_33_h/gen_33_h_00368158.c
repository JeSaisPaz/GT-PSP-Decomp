/* GT PSP EBOOT 0x00368158 - leaf helper */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_00368158(u32 value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_00368158 frame;
  u32 offset;
  s32 state;
  u64 result64;
  u32 result;
  u32 result2;
  u32 result3;
  u32 result4;
  u64 result5;
  u64 result6;
  u64 result7;
  offset = value2 & 0x7fffffff;
  if ((((s32) offset) < 0x3e400000) && ((state = gen_callee_0036ddc8(value, value2), state == 0)))
  {
    return (((u64) gen_data_004b281c) << 32) | ((u32) gen_data_004b2818);
  }
  result5 = gen_callee_0036d394(value, value2, value, value2);
  result2 = (u32) (((u64) result5) >> 0x20);
  result = (u32) result5;
  result5 = gen_callee_0036d394(result, result2, gen_data_004b2820, gen_data_004b2824);
  result5 = gen_callee_0036d328((s32) result5, (s32) (((u64) result5) >> 0x20), gen_data_004b2828, gen_data_004b282c);
  result5 = gen_callee_0036d394(result, result2, (s32) result5, (s32) (((u64) result5) >> 0x20));
  result5 = gen_callee_0036d2b0((s32) result5, (s32) (((u64) result5) >> 0x20), gen_data_004b2830, gen_data_004b2834);
  result5 = gen_callee_0036d394(result, result2, (s32) result5, (s32) (((u64) result5) >> 0x20));
  result5 = gen_callee_0036d328((s32) result5, (s32) (((u64) result5) >> 0x20), gen_data_004b2838, gen_data_004b283c);
  result5 = gen_callee_0036d394(result, result2, (s32) result5, (s32) (((u64) result5) >> 0x20));
  result5 = gen_callee_0036d2b0((s32) result5, (s32) (((u64) result5) >> 0x20), gen_data_004b2840, gen_data_004b2844);
  result5 = gen_callee_0036d394(result, result2, (s32) result5, (s32) (((u64) result5) >> 0x20));
  result5 = gen_callee_0036d328((s32) result5, (s32) (((u64) result5) >> 0x20), gen_data_004b2848, gen_data_004b284c);
  result5 = gen_callee_0036d394(result, result2, (s32) result5, (s32) (((u64) result5) >> 0x20));
  result3 = (u32) (((u64) result5) >> 0x20);
  if (((s32) offset) < 0x3fd33333)
  {
    result6 = gen_callee_0036d394(result, result2, gen_data_004b2850, gen_data_004b2854);
    result5 = gen_callee_0036d394(result, result2, (s32) result5, result3);
    result7 = gen_callee_0036d394(value, value2, value3, value4);
    result5 = gen_callee_0036d2b0((s32) result5, (s32) (((u64) result5) >> 0x20), (s32) result7, (s32) (((u64) result7) >> 0x20));
    result5 = gen_callee_0036d2b0((s32) result6, (s32) (((u64) result6) >> 0x20), (s32) result5, (s32) (((u64) result5) >> 0x20));
    result64 = gen_callee_0036d2b0(gen_data_004b2818, gen_data_004b281c, (s32) result5, (s32) (((u64) result5) >> 0x20));
    return result64;
  }
  if (((s32) offset) < 0x3fe90001)
  {
    state = offset - 0x200000;
    result4 = 0;
    result6 = gen_callee_0036d2b0(gen_data_004b2818, gen_data_004b281c, 0, state);
  }
  else
  {
    result6 = (((u64) gen_u64_004b2864) << 32) | ((u32) gen_data_004b2860);
    result4 = gen_data_004b2858;
    state = gen_data_004b285c;
  }
  frame.f_4c = (u32) (((u64) result6) >> 0x20);
  frame.f_50 = (u32) result6;
  result6 = gen_callee_0036d394(result, result2, gen_data_004b2850, gen_data_004b2854);
  result6 = gen_callee_0036d2b0((s32) result6, (s32) (((u64) result6) >> 0x20), result4, state);
  result5 = gen_callee_0036d394(result, result2, (s32) result5, result3);
  result7 = gen_callee_0036d394(value, value2, value3, value4);
  result5 = gen_callee_0036d2b0((s32) result5, (s32) (((u64) result5) >> 0x20), (s32) result7, (s32) (((u64) result7) >> 0x20));
  result5 = gen_callee_0036d2b0((s32) result6, (s32) (((u64) result6) >> 0x20), (s32) result5, (s32) (((u64) result5) >> 0x20));
  result64 = gen_callee_0036d2b0(frame.f_50, frame.f_4c, (s32) result5, (s32) (((u64) result5) >> 0x20));
  return result64;
}
