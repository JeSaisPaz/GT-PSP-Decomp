/* GT PSP EBOOT 0x00239720 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_save_23_00239720(void *value, u32 value2, u32 value3)
{
  GenFrame_00239720 frame;
  s32 state;
  state = gen_callee_5b25e1_0030736c(value2, value3, frame.f_20, frame.f_1c);
  if (state == 0)
  {
    gen_callee_6c9545_00240960(value, gen_arrs32_004f2ed8);
  }
  else
  {
    gen_callee_f126fe_00240d9c(value, state, frame.f_1c[0], frame.f_20[0]);
  }
  return value;
}
