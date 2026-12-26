/* GT PSP EBOOT 0x00231088 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00231088(GenObj_save_23_arg0_a5acdf *value)
{
  s32 state;
  state = value->f_1c;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8ec8);
  }
  gen_callee_645303_002364cc(0, state);
  return;
}
