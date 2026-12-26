/* GT PSP EBOOT 0x00231040 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00231040(float value_float, GenObj_save_23_arg1_a5acdf *value2)
{
  s32 state;
  state = value2->f_1c;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8ec8);
  }
  gen_callee_345a97_00236480(value_float, state);
  return;
}
