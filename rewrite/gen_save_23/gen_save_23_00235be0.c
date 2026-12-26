/* GT PSP EBOOT 0x00235be0 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00235be0(s32 value, void *value2, u32 value3)
{
  u32 result;
  gen_callee_763173_003304e0(value + 0x124);
  result = gen_callee_a4be92_0041756c(value + 0x14, value2, value3);
  gen_callee_811320_0033057c(value + 0x124);
  return result;
}
