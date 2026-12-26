/* GT PSP EBOOT 0x000801d0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_000801d0(GenObj_front_08_arg0_ac3235 *value, u32 value2, u32 value3_word, u32 value4_word)
{
  u8 value3 = (u8) value3_word;
  u8 value4 = (u8) value4_word;
  u32 result;
  if (value->f_8 == 0)
  {
    return 0;
  }
  result = gen_callee_357a6c_0007fe74(value->f_c, value->f_8, value2, value3, value4);
  return result;
}
