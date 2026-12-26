/* GT PSP EBOOT 0x0036b1b8 - leaf helper */
#include "gen_bulk2_33_h.h"

u64 gen_33_h_0036b1b8(u32 value, u32 value2)
{
  s32 state;
  u32 result;
  u64 result2;
  result2 = gen_callee_0036d394(value, value2, gen_data_004b2918, gen_data_004b291c);
  state = gen_callee_0036b110((s32) result2, (s32) (((u64) result2) >> 0x20));
  result2 = gen_callee_0036dce0(state);
  result = (u32) (((u64) result2) >> 0x20);
  if (state < 0)
  {
    result2 = gen_callee_0036d328((s32) result2, result, gen_data_004b2920, gen_data_004b2924);
    result2 = gen_callee_0036d394((s32) result2, (s32) (((u64) result2) >> 0x20), gen_data_004b2928, gen_data_004b292c);
    result2 = gen_callee_0036d328(value, value2, (s32) result2, (s32) (((u64) result2) >> 0x20));
    result = gen_callee_0036b110((s32) result2, (s32) (((u64) result2) >> 0x20));
    return (((u64) state) << 32) | ((u32) result);
  }
  result2 = gen_callee_0036d394((s32) result2, result, gen_data_004b2928, gen_data_004b292c);
  result2 = gen_callee_0036d328(value, value2, (s32) result2, (s32) (((u64) result2) >> 0x20));
  result = gen_callee_0036b110((s32) result2, (s32) (((u64) result2) >> 0x20));
  return (((u64) state) << 32) | ((u32) result);
}
