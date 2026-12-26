/* GT PSP EBOOT 0x0008de08 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008de08(s32 *object, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  s32 state;
  state = gen_callee_34f438_0008d568(object);
  if (state == 0)
  {
    return;
  }
  gen_callee_0fec8e_0008dd60((*object) + 0x14, 1);
  gen_callee_1048bd_0008dd28((*object) + 0x14, value2);
  gen_callee_d2c30a_0008d984((*object) + 0x14);
  return;
}
