/* GT PSP EBOOT 0x0032b060 - leaf helper */
#include "gen_bulk2_2c_r.h"

void gen_2c_r_0032b060(void)
{
  GenFrame_0032b060 frame;
  u32 result;
  if (gen_u8_0056515c == '\0')
  {
    gen_u8_0056515c = '\x01';
    frame.f_1c = 0x1000;
    GT_STORE_P(frame.f_18 , gen_code_0032aff8);
    frame.f_14 = 0;
    frame.f_20 = 0;
    result = gen_callee_0032a314(0, 0);
    result = gen_callee_0032a134(result);
    gen_data_00565158 = gen_callee_0031792c(&frame.f_18, &frame.f_20, result, 0);
  }
  return;
}
