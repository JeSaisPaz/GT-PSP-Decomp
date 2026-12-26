/* GT PSP EBOOT 0x0032e3e4 - leaf helper */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032e3e4(u32 *object)
{
  u32 result;
  void *handle;
  u32 result2;
  u32 result3;
  result = gen_callee_0032a0b0();
  handle = gen_callee_00331214();
  gen_callee_003304e0(handle);
  result2 = gen_callee_00476f08();
  result3 = gen_callee_0032d8e4(0x2c00);
  *object = result3;
  gen_callee_0033057c(handle);
  gen_callee_0032a0a4(result);
  return result2;
}
