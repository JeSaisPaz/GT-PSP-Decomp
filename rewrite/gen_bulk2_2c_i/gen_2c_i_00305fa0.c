/* GT PSP EBOOT 0x00305fa0 - leaf helper */
#include "gen_bulk2_2c_i.h"

void gen_2c_i_00305fa0(void *value, u32 value2)
{
  GenFrame_00305fa0 frame;
  if (gen_data_00543348 != 0)
  {
    gen_callee2_00305f98(frame.f_40);
    gen_callee_00305b5c(value, value2, frame.f_40);
    frame.f_60 = 3;
    frame.f_50 = 0xffffffff;
    frame.f_48 = 0x28;
    frame.f_5c = 0;
    frame.f_58 = 0;
    frame.f_54 = 0xffffffff;
    frame.f_44 = 0;
    GT_STORE_P(frame.f_4c , frame.f_40);
    gen_callee_00305538(&frame.f_60);
  }
  return;
}
