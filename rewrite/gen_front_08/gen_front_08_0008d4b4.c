/* GT PSP EBOOT 0x0008d4b4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008d4b4(s32 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  gen_callee_d9813d_0008d080(*object, value2, value3, value4, value5, value6);
  gen_callee_f3fcd5_0008d278((*object) + 0x14, value2, value3, value4, value5, value6);
  return;
}
