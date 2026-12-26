/* GT PSP EBOOT 0x00300d5c - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_00300d5c(u32 *object, u32 value2, u32 value3)
{
  u32 result;
  u32 result2;
  (void) value2;
  result2 = *object;
  result = gen_callee_23438b_002ffb98(object, value2);
  gen_callee_e53e1f_00300c78(result2, result, value3);
  return;
}
