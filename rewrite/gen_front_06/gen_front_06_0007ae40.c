/* GT PSP EBOOT 0x0007ae40 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_0007ae40(GenObj_front_06_arg0_8fdd3a *value, u32 value2, u32 value3_word, u32 value4_word)
{
  u8 value3 = (u8) value3_word;
  u8 value4 = (u8) value4_word;
  s32 state;
  state = gen_callee_d798dc_000801d0(value->f_74, value2, value3, value4);
  return (u8) (state != 0);
}
