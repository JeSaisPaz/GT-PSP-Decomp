/* GT PSP EBOOT 0x003d7f9c - leaf helper */
#include "gen_bulk2_3d_a.h"

void gen_3d_a_003d7f9c(GenObj_3d_a_arg0_d03d33 *value)
{
  s32 state;
  state = value->f_c;
  if (state == 0)
  {
    return;
  }
  gen_callee_00112ab8(state);
  gen_callee3_00360654(state);
  return;
}
