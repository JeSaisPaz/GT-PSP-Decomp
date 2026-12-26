/* GT PSP EBOOT 0x0036b37c - leaf helper */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_0036b37c(float fvalue)
{
  s32 state;
  u32 result;
  u32 result2;
  u32 result3;
  u64 result4;
  result4 = gen_callee_0036cf28(fvalue);
  result2 = (u32) (((u64) result4) >> 0x20);
  result = (u32) result4;
  result4 = gen_callee_0036d394(result, result2, gen_data_004b2930, gen_data_004b2934);
  state = gen_callee_0036b110((s32) result4, (s32) (((u64) result4) >> 0x20));
  result4 = gen_callee_0036dce0(state);
  result3 = (u32) (((u64) result4) >> 0x20);
  if (state < 0)
  {
    result4 = gen_callee_0036d328((s32) result4, result3, gen_data_004b2938, gen_data_004b293c);
    result4 = gen_callee_0036d394((s32) result4, (s32) (((u64) result4) >> 0x20), gen_data_004b2940, gen_data_004b2944);
    result4 = gen_callee_0036d328(result, result2, (s32) result4, (s32) (((u64) result4) >> 0x20));
    result = gen_callee_0036b110((s32) result4, (s32) (((u64) result4) >> 0x20));
    return (((u64) state) << 32) | ((u32) result);
  }
  result4 = gen_callee_0036d394((s32) result4, result3, gen_data_004b2940, gen_data_004b2944);
  result4 = gen_callee_0036d328(result, result2, (s32) result4, (s32) (((u64) result4) >> 0x20));
  result = gen_callee_0036b110((s32) result4, (s32) (((u64) result4) >> 0x20));
  return (((u64) state) << 32) | ((u32) result);
}
