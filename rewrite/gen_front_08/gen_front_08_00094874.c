/* GT PSP EBOOT 0x00094874 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00094874(void)
{
  s32 offset;
  u32 result;
  s32 offset2;
  offset = gen_callee_c11304_000f4a9c();
  result = gen_callee_35921c_000ad340();
  offset2 = gen_callee_76b428_000ad348(result);
  return ((offset + offset2) + 0x1fU) & 0xfffffff0;
}
