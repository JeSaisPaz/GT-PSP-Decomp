/* GT PSP EBOOT 0x0033ca40 - leaf helper */
#include "gen_bulk2_2c_u_nt.h"

void gen_2c_u_nt_0033ca40(void *value, void *value2, u32 value3)
{
  GenFrame_0033ca40 frame;
  frame.f_20 = 0;
  frame.f_1c = 0;
  frame.f_18 = value3;
  gen_callee_0033c950(value, value2, 4, &frame.f_20, 0xc, 1);
  return;
}
