/* GT PSP EBOOT 0x003063a4 - leaf helper */
#include "gen_bulk2_2c_i.h"

void gen_2c_i_003063a4(u32 value, u32 value2)
{
  GenFrame_003063a4 frame;
  (void) value;
  if (gen_data_00543348 != 0)
  {
    frame.f_40 = 2;
    GT_STORE_P(frame.f_2c , frame.f_20);
    frame.f_30 = 0xffffffff;
    frame.f_28 = 4;
    frame.f_3c = 0;
    frame.f_38 = 0;
    frame.f_34 = 0xffffffff;
    frame.f_24 = 0;
    frame.f_20[0] = value2;
    gen_callee_00305538(&frame.f_40);
  }
  return;
}
