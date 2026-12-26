/* GT PSP EBOOT 0x00096b24 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00096b24(float value, u32 *object2, u32 value3)
{
  s32 state;
  state = gen_callee_5e0f39_00095e34(object2);
  if (state == 0)
  {
    return;
  }
  gen_callee_ccbe78_00096a94(value, *object2, value3);
  return;
}
