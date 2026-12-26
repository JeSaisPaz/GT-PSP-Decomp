/* GT PSP EBOOT 0x00062174 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_06_00062174(void)
{
  s32 offset;
  s32 offset2;
  s32 result;
  offset = gen_callee_1f9ad0_000626e8();
  offset2 = gen_callee_c31388_000a17fc();
  result = gen_callee_575e13_000935c8();
  return (offset + offset2) + (result * 2);
}
