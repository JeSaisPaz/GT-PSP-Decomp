/* GT PSP EBOOT 0x0009d954 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009d954(void)
{
  s32 offset;
  offset = gen_callee_7af4ff_001496c8();
  return (offset + 0xfU) & 0xfffffff0;
}
