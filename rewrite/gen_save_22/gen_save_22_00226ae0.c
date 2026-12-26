/* GT PSP EBOOT 0x00226ae0 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00226ae0(void)
{
  s32 state;
  do
  {
    if (gen_data_00565174 != 1)
    {
      return;
    }
    gen_callee_1bd57e_0032a2b8(1000);
    state = gen_callee_fe5f67_00316844();
  }
  while (state == 0);
  return;
}
