/* GT PSP EBOOT 0x0005a6f8 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005a6f8(s32 *object, u32 value2_word, u32 value3_word, u32 value4_word)
{
  u8 value2 = (u8) value2_word;
  u8 value3 = (u8) value3_word;
  u8 value4 = (u8) value4_word;
  gen_callee_a19706_00114298((*object) + 0x5cc, value2, value3, value4);
  return;
}
