/* GT PSP EBOOT 0x003e0458 - leaf helper */
#include "gen_bulk2_3d_d.h"

void gen_3d_d_003e0458(GenObj_3d_d_arg0_d03d33 *value)
{
  s32 state;
  state = value->f_c;
  if (state == 0)
  {
    return;
  }
  gen_callee_0015ea20(state);
  gen_callee3_00360654(state);
  return;
}
