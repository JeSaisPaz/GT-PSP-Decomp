/* GT PSP EBOOT 0x00227d58 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00227d58(void *value)
{
  s32 state;
  state = gen_callee_430d1c_0032e5e0(gen_arrs32_00565170);
  if (state != 0)
  {
    do
    {
      if (gen_data_00565174 != 1)
      {
        if (gen_data_00565174 == 2)
        {
          gen_callee_d76c68_00227a74(value);
          return;
        }
        return;
      }
      gen_callee_1bd57e_0032a2b8(1000);
      state = gen_callee_fe5f67_00316844();
    }
    while (state == 0);
  }
  return;
}
