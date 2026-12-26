/* GT PSP EBOOT 0x0033c7b0 - leaf helper */
#include "gen_bulk2_2c_u_nt.h"

s32 gen_2c_u_nt_0033c7b0(s32 value, void *value2)
{
  s16 result;
  gen_callee_003304e0(value + 300);
  result = gen_callee_0033ad84(value + 0x154, value2);
  gen_callee_0033057c(value + 300);
  return (s32) result;
}
