/* GT PSP EBOOT 0x00099da4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00099da4(s32 value, u32 value2, u32 value3, u32 value4_word, u32 value5_word, u32 value6, u32 value7, float fvalue8, float fvalue9)
{
  u8 value4 = (u8) value4_word;
  u8 value5 = (u8) value5_word;
  gen_callee_7e8d39_00099c3c(value + 4, value2, value3, value4, value5, value6, value7, fvalue8, fvalue9);
  return;
}
