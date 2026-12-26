/* GT PSP EBOOT 0x0001c9a0 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_0001c9a0(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00324dcc(gen_arru8_004deae0);
      gen_data_004deadc = 0;
      gen_data_004dead8 = 0;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    if (gen_data_004dead8 != 0)
    {
      gen_callee2_00257930(gen_data_004dead8);
    }
    if (gen_data_004deadc != 0)
    {
      gen_callee2_00257930(gen_data_004deadc);
    }
    gen_callee_00324dc4(gen_arru8_004deae0);
    return;
  }
  return;
}
