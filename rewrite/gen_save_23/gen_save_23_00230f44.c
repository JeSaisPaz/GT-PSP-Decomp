/* GT PSP EBOOT 0x00230f44 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00230f44(GenObj_save_23_arg0_a5acdf *value, void *value2)
{
  s32 state;
  s32 state2;
  state = gen_callee_83afe4_00331fd8(value2, gen_arru8_004a8ef4);
  if (state == 0)
  {
    return;
  }
  state2 = value->f_1c;
  if (state2 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8ec8);
  }
  gen_callee_20a86d_00236348(state2, value2);
  return;
}
