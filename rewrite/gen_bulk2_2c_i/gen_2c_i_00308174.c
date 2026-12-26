/* GT PSP EBOOT 0x00308174 - leaf helper */
#include "gen_bulk2_2c_i.h"

u32 gen_2c_i_00308174(void *value, u32 value2)
{
  GenFrame_00308174 frame;
  s32 state;
  gen_callee_00308c04(frame.f_130);
  state = gen_callee2_00307b3c(value, value2, frame.f_130);
  if (state != 0)
  {
    gen_callee_00308778(frame.f_130);
  }
  gen_callee_00308808(frame.f_130);
  return (u8) (state != 0);
}
