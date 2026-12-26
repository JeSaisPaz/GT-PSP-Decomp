/* GT PSP EBOOT 0x00231114 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00231114(GenObj_save_23_arg0_a5acdf *value)
{
  s32 state;
  gen_callee_577860_00230e98(value, 0);
  gen_callee_acfdda_00231088(value);
  state = value->f_1c;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8ec8);
  }
  gen_callee_8f79d1_002366fc(state);
  return;
}
