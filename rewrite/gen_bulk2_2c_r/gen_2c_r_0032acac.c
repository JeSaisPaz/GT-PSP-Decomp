/* GT PSP EBOOT 0x0032acac - leaf helper */
#include "gen_bulk2_2c_r.h"

u32 gen_2c_r_0032acac(u32 value, u32 value2, u32 value3)
{
  GenFrame_0032acac frame;
  frame.f_1c = value;
  frame.f_18 = value2;
  frame.f_14 = value3;
  gen_callee_0032abe4(gen_code_0032a930, &frame.f_20);
  return frame.f_20;
}
