/* GT PSP EBOOT 0x00090cc8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00090cc8(s32 value, s32 value2)
{
  s32 rest = (s16) value2;
  s32 negative = 0;
  s32 step;
  u32 bits = 1;
  s32 half = 0;
  if (rest < 0)
  {
    rest = (s16) (-rest);
    negative = 1;
  }

  if (rest >= 2)
  {
    step = 2;
    do
    {
      rest = (s16) (rest - step);
      bits = bits + 2;
      step = 1 << (bits & 0x1f);
    }
    while (step <= rest);
    half = ((s32) bits) >> 1;
  }

  value = value + 0x28;
  gen_callee_c08ba8_00318a60(value, 0, half, half >> 0x1f, 3);
  gen_callee_c08ba8_00318a60(value, 0, negative, 0, 1);
  gen_callee_c08ba8_00318a60(value, 0, rest, rest >> 0x1f, bits);
  return;
}
