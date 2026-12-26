/* GT PSP EBOOT 0x0032a250 - leaf helper */
#include "gen_bulk2_2c_r.h"

void gen_2c_r_0032a250(void)
{
  GenFrame_0032a250 frame;
  GT_STORE_P(frame.f_20 , gen_code_0032a230);
  frame.f_1c = 0;
  gen_data_00564d84 = gen_callee_0031796c(&frame.f_20, 0, 1);
  return;
}
