/* GT PSP EBOOT 0x00231160 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00231160(GenObj_save_23_arg0_a5acdf *value, u32 value2)
{
  s32 state;
  gen_callee_ffd8a4_00231114(value);
  state = value->f_1c;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8ec8);
  }
  gen_callee_2225cf_0023673c(state, value2, 0);
  return;
}
