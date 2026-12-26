/* GT PSP EBOOT 0x0023133c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_0023133c(GenObj_save_23_arg0_6216ce *value)
{
  s32 state;
  state = value->f_18;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8ec8);
  }
  gen_callee_8f79d1_002366fc(state);
  return;
}
