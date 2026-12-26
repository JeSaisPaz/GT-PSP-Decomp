/* GT PSP EBOOT 0x00226a84 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00226a84(void *value)
{
  s32 state;
  do
  {
    state = gen_callee_ec5d40_002c7a58(value);
    if (state != 0)
    {
      return;
    }
    gen_callee_1bd57e_0032a2b8(1000);
    state = gen_callee_fe5f67_00316844();
  }
  while (state == 0);
  gen_callee_9d232f_002c7bf4(value);
  return;
}
