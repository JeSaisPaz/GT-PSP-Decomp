/* GT PSP EBOOT 0x0031d52c - leaf helper */
#include "gen_bulk2_2c_o.h"

u64 gen_2c_o_0031d52c(u32 value, s32 value2)
{
  u32 result;
  u32 result2;
  result = gen_callee_0031d4d8(value, value2 * 2);
  result2 = gen_callee_0031d4d8(value, (value2 * 2) + 1);
  return (((u64) result2) << 32) | ((u32) result);
}
