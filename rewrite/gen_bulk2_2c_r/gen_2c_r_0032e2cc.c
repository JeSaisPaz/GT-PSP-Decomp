/* GT PSP EBOOT 0x0032e2cc - leaf helper */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032e2cc(void)
{
  s32 state;
  state = gen_callee2_0032e1c8();
  if (state != 0)
  {
    gen_callee_0032aeb8(gen_arrs32_005650fc);
    state = gen_callee_00476f50();
    if ((((-1) < state) && ((state = gen_callee_00476f48(0x8000, 0x11), (-1) < state))) && ((state = gen_callee_00476f38(gen_code_0032e2c4, 0), (-1) < state)))
    {
      gen_data_004dcc88 = state;
      return 1;
    }
  }
  return 0;
}
