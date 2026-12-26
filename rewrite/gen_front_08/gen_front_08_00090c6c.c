/* GT PSP EBOOT 0x00090c6c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_08_00090c6c(s32 value)
{
  s32 offset;
  u32 offset2;
  s64 state;
  offset2 = 0;
  while (state = gen_callee_71bb19_00318958(value + 0x28, 1), state != 0)
  {
    offset2 = offset2 + 1;
  }

  offset = gen_callee_71bb19_00318958(value + 0x28, offset2);
  return (1 << (offset2 & 0x1f)) + offset;
}
