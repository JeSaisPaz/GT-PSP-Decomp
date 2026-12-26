/* GT PSP EBOOT 0x00078a00 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_00078a00(s32 value, void *value2)
{
  u32 result;
  result = gen_callee_9a03e8_002ee93c(value2);
  gen_callee_e36c88_002ee924(value2);
  return gen_callee_801cb2_000788f0(value + 4, value2, (result & 0x180) != 0, 0);
}
