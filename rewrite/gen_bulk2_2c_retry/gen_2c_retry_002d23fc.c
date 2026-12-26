/* GT PSP EBOOT 0x002d23fc - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_2c_retry_002d23fc(s32 value)
{
  s32 state;
  u32 result;
  state = gen_callee_f59ab8_003277d8(value, 0);
  if (state != 0)
  {
    result = gen_callee_9a15e3_0043a24c(value, state);
    gen_callee_c58762_00326934(value + 0x1c, result, 1);
  }
  return state;
}
