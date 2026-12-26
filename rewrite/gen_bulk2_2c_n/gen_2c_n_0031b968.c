/* GT PSP EBOOT 0x0031b968 - leaf helper */
#include "gen_bulk2_2c_n.h"

u32 gen_2c_n_0031b968(s32 value)
{
  u32 result;
  gen_callee2_003304e0(value + 0xc);
  result = gen_callee_0031bdb0(value);
  gen_callee2_0033057c(value + 0xc);
  return result;
}
