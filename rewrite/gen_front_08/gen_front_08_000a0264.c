/* GT PSP EBOOT 0x000a0264 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_08_000a0264(GenObj_front_08_arg0_83c247 *value)
{
  s32 state;
  s32 word;
  state = gen_callee_079e47_000a0218(value);
  word = 0;
  if (state != 0)
  {
    word = value->f_1e4 + 0x400;
  }
  return word;
}
