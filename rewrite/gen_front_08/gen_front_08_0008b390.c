/* GT PSP EBOOT 0x0008b390 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_08_0008b390(void)
{
  s32 offset;
  s32 offset2;
  offset = gen_callee_c06561_000d5fd8();
  offset2 = gen_callee_0360c4_000eb80c(4);
  return offset + offset2;
}
