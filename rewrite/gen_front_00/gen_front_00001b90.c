/* GT PSP EBOOT 0x00001b90 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_00001b90(void)
{
  s32 state;
  do
  {
    state = gen_callee_00316844();
    if (state != 0)
    {
      return;
    }
    state = gen_callee_003167a4();
  }
  while (state == 0);
  return;
}
