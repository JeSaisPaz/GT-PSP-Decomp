/* GT PSP EBOOT 0x002311b4 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002311b4(GenObj_save_23_arg0_6216ce *value, u32 value2, u32 value3)
{
  s32 state;
  s32 state2;
  state = value->f_18;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8ec8);
  }
  gen_callee_2225cf_0023673c(state, value2, 0);
  state2 = value->f_18;
  if (state2 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8ec8);
  }
  gen_callee_27ad93_0023666c(state2, value3);
  return;
}
