/* GT PSP EBOOT 0x00090d88 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_08_00090d88(s32 value)
{
  s16 offset;
  s32 result;
  s32 state;
  value = value + 0x28;
  result = gen_callee_71bb19_00318958(value, 3);
  state = gen_callee_71bb19_00318958(value, 1);
  offset = gen_callee_71bb19_00318958(value, (result * 2) + 1);
  offset = offset + (*((s16 *) (((void *) gen_arrs16_004d907c) + (result * 2))));
  if (state != 0)
  {
    offset = -offset;
  }
  return (s32) offset;
}
