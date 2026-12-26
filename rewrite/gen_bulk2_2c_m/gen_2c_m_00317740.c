/* GT PSP EBOOT 0x00317740 - leaf helper */
#include "gen_bulk2_2c_m.h"

u64 gen_2c_m_00317740(u32 value, s32 value2)
{
  u32 result;
  u32 result2;
  u32 state;
  u32 result3;
  u32 result4;
  state = value + 0xa8c0;
  value2 = ((u32) (state < value)) + value2;
  result = gen_callee_0036b518(state, value2, 0x15180, 0);
  result3 = gen_callee_00317420(result);
  result2 = gen_callee_0036bba4(state, value2, 0x15180, 0);
  result4 = gen_callee_003176a8(result2);
  return (((u64) result4) << 32) | ((u32) result3);
}
