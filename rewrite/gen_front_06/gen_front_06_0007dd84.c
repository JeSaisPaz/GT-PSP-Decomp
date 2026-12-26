/* GT PSP EBOOT 0x0007dd84 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007dd84(u32 value, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  u32 result;
  result = gen_callee_70124d_0007d95c(value2);
  gen_callee_f0a9a1_0007dd40(value, result, value3);
  return;
}
